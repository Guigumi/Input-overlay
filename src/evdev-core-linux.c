#define _GNU_SOURCE

#include "evdev-core-linux.h"

#include <errno.h>
#include <fcntl.h>
#include <glob.h>
#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <poll.h>
#include <pthread.h>
#include <stdint.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/eventfd.h>
#include <unistd.h>

#define EVDEV_SUBSCRIBER_MAX 2u
#define EVDEV_POLL_TIMEOUT_MS 100

struct evdev_device {
	int fd;
	bool keyboard;
	bool mouse;
};

struct evdev_subscriber {
	evdev_event_callback callback;
	void *context;
	bool keyboard;
	bool mouse;
};

static pthread_mutex_t lifecycle_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t subscriber_lock = PTHREAD_MUTEX_INITIALIZER;
static struct evdev_device devices[EVDEV_CORE_MAX_DEVICES];
static size_t device_count;
static struct evdev_subscriber subscribers[EVDEV_SUBSCRIBER_MAX];
static size_t subscriber_count;
static pthread_t event_thread;
static bool event_thread_started;
/* The flag guarantees shutdown even if signaling the eventfd fails. */
static atomic_bool stop_requested;
static int stop_event_fd = -1;

#define BITS_PER_LONG (sizeof(unsigned long) * 8u)
#define BIT_WORDS(max) (((max) / BITS_PER_LONG) + 1u)

static bool bit_is_set(const unsigned long *bits, unsigned int bit)
{
	return (bits[bit / BITS_PER_LONG] & (1ul << (bit % BITS_PER_LONG))) != 0;
}

void evdev_core_classify_device(const struct evdev_device_caps *caps, bool *keyboard, bool *mouse)
{
	if (!caps || !keyboard || !mouse)
		return;
	*keyboard = caps->has_ev_key && caps->has_keyboard_key;
	*mouse = caps->has_ev_key &&
		 (caps->has_btn_left || caps->has_btn_right || (caps->has_rel && (caps->has_rel_x || caps->has_rel_y)));
}

static bool read_device_caps(int fd, struct evdev_device_caps *caps)
{
	unsigned long event_bits[BIT_WORDS(EV_MAX)] = {0};
	unsigned long key_bits[BIT_WORDS(KEY_MAX)] = {0};
	unsigned long rel_bits[BIT_WORDS(REL_MAX)] = {0};
	if (ioctl(fd, EVIOCGBIT(0, sizeof(event_bits)), event_bits) < 0)
		return false;
	caps->has_ev_key = bit_is_set(event_bits, EV_KEY);
	caps->has_rel = bit_is_set(event_bits, EV_REL);
	if (caps->has_ev_key && ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(key_bits)), key_bits) < 0)
		return false;
	if (caps->has_rel && ioctl(fd, EVIOCGBIT(EV_REL, sizeof(rel_bits)), rel_bits) < 0)
		return false;
	caps->has_keyboard_key = caps->has_ev_key && bit_is_set(key_bits, KEY_A) &&
				 bit_is_set(key_bits, KEY_SPACE) && bit_is_set(key_bits, KEY_ENTER);
	caps->has_btn_left = caps->has_ev_key && bit_is_set(key_bits, BTN_LEFT);
	caps->has_btn_right = caps->has_ev_key && bit_is_set(key_bits, BTN_RIGHT);
	caps->has_rel_x = caps->has_rel && bit_is_set(rel_bits, REL_X);
	caps->has_rel_y = caps->has_rel && bit_is_set(rel_bits, REL_Y);
	return true;
}

static bool enumerate_devices(void)
{
	glob_t paths = {0};
	if (glob("/dev/input/event*", 0, NULL, &paths) != 0)
		return false;

	for (size_t i = 0; i < paths.gl_pathc && device_count < EVDEV_CORE_MAX_DEVICES; i++) {
		const int fd = open(paths.gl_pathv[i], O_RDONLY | O_NONBLOCK | O_CLOEXEC);
		if (fd < 0)
			continue;
		struct evdev_device_caps caps = {0};
		bool keyboard;
		bool mouse;
		if (!read_device_caps(fd, &caps)) {
			close(fd);
			continue;
		}
		evdev_core_classify_device(&caps, &keyboard, &mouse);
		if (!keyboard && !mouse) {
			close(fd);
			continue;
		}
		devices[device_count++] = (struct evdev_device){
			.fd = fd,
			.keyboard = keyboard,
			.mouse = mouse,
		};
	}
	globfree(&paths);
	return device_count > 0;
}

static bool has_requested_device(bool keyboard, bool mouse)
{
	for (size_t i = 0; i < device_count; i++) {
		if (devices[i].fd >= 0 && ((keyboard && devices[i].keyboard) || (mouse && devices[i].mouse)))
			return true;
	}
	return false;
}

static void dispatch_event(unsigned int slot, unsigned int type, unsigned int code, int value, bool is_keyboard,
			   bool is_mouse)
{
	pthread_mutex_lock(&subscriber_lock);
	for (size_t i = 0; i < subscriber_count; i++) {
		const struct evdev_subscriber *subscriber = &subscribers[i];
		if ((is_keyboard && subscriber->keyboard) || (is_mouse && subscriber->mouse))
			subscriber->callback(subscriber->context, slot, type, code, value);
	}
	pthread_mutex_unlock(&subscriber_lock);
}

static void *evdev_event_thread(void *unused)
{
	(void)unused;
	struct pollfd poll_fds[EVDEV_CORE_MAX_DEVICES + 1];
	while (!atomic_load(&stop_requested)) {
		poll_fds[0] = (struct pollfd){.fd = stop_event_fd, .events = POLLIN};
		for (size_t i = 0; i < device_count; i++)
			poll_fds[i + 1] = (struct pollfd){.fd = devices[i].fd, .events = POLLIN};
		const int ready = poll(poll_fds, device_count + 1, EVDEV_POLL_TIMEOUT_MS);
		if (ready < 0) {
			if (errno == EINTR)
				continue;
			break;
		}
		if (poll_fds[0].revents & POLLIN)
			break;
		for (size_t i = 0; i < device_count; i++) {
			struct evdev_device *device = &devices[i];
			if (device->fd < 0)
				continue;
			if (poll_fds[i + 1].revents & (POLLERR | POLLHUP | POLLNVAL)) {
				dispatch_event((unsigned int)i, EVDEV_CORE_EVENT_DEVICE_REMOVED, 0, 0, device->keyboard,
					       device->mouse);
				close(device->fd);
				device->fd = -1;
				device->keyboard = false;
				device->mouse = false;
				continue;
			}
			if (!(poll_fds[i + 1].revents & POLLIN))
				continue;
			struct input_event events[32];
			for (;;) {
				const ssize_t bytes = read(device->fd, events, sizeof(events));
				if (bytes < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))
					break;
				if (bytes < 0 && errno == EINTR)
					continue;
				if (bytes <= 0 || bytes % (ssize_t)sizeof(events[0]) != 0) {
					dispatch_event((unsigned int)i, EVDEV_CORE_EVENT_DEVICE_REMOVED, 0, 0,
						       device->keyboard, device->mouse);
					close(device->fd);
					device->fd = -1;
					device->keyboard = false;
					device->mouse = false;
					break;
				}
				const size_t event_count = (size_t)bytes / sizeof(events[0]);
				for (size_t j = 0; j < event_count; j++)
					dispatch_event((unsigned int)i, events[j].type, events[j].code, events[j].value,
						       device->keyboard, device->mouse);
			}
		}
	}
	return NULL;
}

static void close_devices(void)
{
	for (size_t i = 0; i < device_count; i++) {
		if (devices[i].fd >= 0)
			close(devices[i].fd);
		devices[i] = (struct evdev_device){.fd = -1};
	}
	device_count = 0;
}

bool evdev_core_subscribe(evdev_event_callback callback, void *context, bool keyboard, bool mouse)
{
	if (!callback || (!keyboard && !mouse))
		return false;
	pthread_mutex_lock(&lifecycle_lock);
	pthread_mutex_lock(&subscriber_lock);
	for (size_t i = 0; i < subscriber_count; i++) {
		if (subscribers[i].callback == callback && subscribers[i].context == context) {
			pthread_mutex_unlock(&subscriber_lock);
			pthread_mutex_unlock(&lifecycle_lock);
			return true;
		}
	}
	pthread_mutex_unlock(&subscriber_lock);

	const bool starting = subscriber_count == 0;
	if (starting && !enumerate_devices()) {
		close_devices();
		pthread_mutex_unlock(&lifecycle_lock);
		return false;
	}
	if (!has_requested_device(keyboard, mouse)) {
		if (starting)
			close_devices();
		pthread_mutex_unlock(&lifecycle_lock);
		return false;
	}

	if (subscriber_count >= EVDEV_SUBSCRIBER_MAX) {
		if (starting)
			close_devices();
		pthread_mutex_unlock(&lifecycle_lock);
		return false;
	}

	pthread_mutex_lock(&subscriber_lock);
	subscribers[subscriber_count++] = (struct evdev_subscriber){
		.callback = callback,
		.context = context,
		.keyboard = keyboard,
		.mouse = mouse,
	};
	pthread_mutex_unlock(&subscriber_lock);

	if (starting) {
		atomic_store(&stop_requested, false);
		stop_event_fd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
		if (stop_event_fd < 0 || pthread_create(&event_thread, NULL, evdev_event_thread, NULL) != 0) {
			pthread_mutex_lock(&subscriber_lock);
			subscriber_count = 0;
			pthread_mutex_unlock(&subscriber_lock);
			if (stop_event_fd >= 0)
				close(stop_event_fd);
			stop_event_fd = -1;
			close_devices();
			pthread_mutex_unlock(&lifecycle_lock);
			return false;
		}
		event_thread_started = true;
	}
	pthread_mutex_unlock(&lifecycle_lock);
	return true;
}

void evdev_core_unsubscribe(evdev_event_callback callback, void *context)
{
	pthread_mutex_lock(&lifecycle_lock);
	pthread_mutex_lock(&subscriber_lock);
	for (size_t i = 0; i < subscriber_count; i++) {
		if (subscribers[i].callback == callback && subscribers[i].context == context) {
			subscribers[i] = subscribers[subscriber_count - 1];
			subscriber_count--;
			break;
		}
	}
	const bool stopping = subscriber_count == 0 && event_thread_started;
	pthread_mutex_unlock(&subscriber_lock);

	if (stopping) {
		const uint64_t stop = 1;
		atomic_store(&stop_requested, true);
		ssize_t bytes;
		do {
			bytes = write(stop_event_fd, &stop, sizeof(stop));
		} while (bytes < 0 && errno == EINTR);
		pthread_join(event_thread, NULL);
		event_thread_started = false;
		close(stop_event_fd);
		stop_event_fd = -1;
		close_devices();
	}
	pthread_mutex_unlock(&lifecycle_lock);
}
