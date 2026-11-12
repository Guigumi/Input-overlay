#include "raw-input-window.h"

#include <stdbool.h>

struct raw_input_window_config {
	WNDPROC proc;
	HINSTANCE instance;
	LPCWSTR class_name;
	bool has_reconcile_timer;
	bool has_ownership_timer;
	bool has_device_change;
	UINT reconcile_timer_id;
	UINT reconcile_timer_ms;
	UINT ownership_timer_id;
	UINT ownership_timer_ms;
};

static struct raw_input_window_state {
	HWND window;
	DWORD thread_id;
} g_raw_window;

static LRESULT CALLBACK raw_input_default_window_proc(HWND window, UINT message,
						      WPARAM wparam, LPARAM lparam)
{
	if (message == WM_CLOSE) {
		DestroyWindow(window);
		return 0;
	}
	if (message == WM_DESTROY) {
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProcW(window, message, wparam, lparam);
}

static LRESULT CALLBACK raw_input_window_proc(HWND window, UINT message,
					      WPARAM wparam, LPARAM lparam)
{
	/* Chama o procedimento do chamador primeiro; ele pode retornar 0 para
	 * indicar que tratou a mensagem. */
	struct raw_input_window_config *config =
		(struct raw_input_window_config *)GetWindowLongPtrW(window, GWLP_USERDATA);
	if (config && config->proc) {
		LRESULT result = config->proc(window, message, wparam, lparam);
		if (result != 0)
			return result;
	}

	if (message == WM_CLOSE) {
		DestroyWindow(window);
		return 0;
	}
	if (message == WM_DESTROY) {
		PostQuitMessage(0);
		return 0;
	}
	if (message == WM_TIMER && config) {
		if (wparam == config->reconcile_timer_id ||
		    wparam == config->ownership_timer_id) {
			return 0;
		}
	}
	return DefWindowProcW(window, message, wparam, lparam);
}

bool raw_input_window_register_device(HWND window, UINT usage_page, UINT usage,
				      DWORD flags)
{
	RAWINPUTDEVICE device = {0};
	device.usUsagePage = usage_page;
	device.usUsage = usage;
	device.dwFlags = flags;
	device.hwndTarget = window;
	return RegisterRawInputDevices(&device, 1, sizeof(device)) != FALSE;
}

bool raw_input_window_unregister_device(UINT usage_page, UINT usage)
{
	RAWINPUTDEVICE device = {0};
	device.usUsagePage = usage_page;
	device.usUsage = usage;
	device.dwFlags = RIDEV_REMOVE;
	return RegisterRawInputDevices(&device, 1, sizeof(device)) != FALSE;
}

bool raw_input_window_query_registered(UINT usage_page, UINT usage,
				       RAWINPUTDEVICE *result, bool *found)
{
	*found = false;
	UINT count = 0;
	if (GetRegisteredRawInputDevices(NULL, &count, sizeof(RAWINPUTDEVICE)) != 0)
		return false;
	if (!count)
		return true;

	RAWINPUTDEVICE *devices = HeapAlloc(GetProcessHeap(), 0, count * sizeof(*devices));
	if (!devices)
		return false;

	const UINT found_count =
		GetRegisteredRawInputDevices(devices, &count, sizeof(*devices));
	const bool success = found_count != (UINT)-1;
	if (success) {
		for (UINT i = 0; i < found_count; i++) {
			if (devices[i].usUsagePage == usage_page &&
			    devices[i].usUsage == usage) {
				*result = devices[i];
				*found = true;
				break;
			}
		}
	}
	HeapFree(GetProcessHeap(), 0, devices);
	return success;
}

HWND raw_input_window_create(WNDPROC proc, HINSTANCE instance)
{
	return raw_input_window_create_ex(proc, instance, L"RawInputWindow", false, 0,
					  false, 0, 0, 0);
}

HWND raw_input_window_create_ex(WNDPROC proc, HINSTANCE instance, LPCWSTR class_name,
				bool has_reconcile_timer, UINT reconcile_timer_ms,
				bool has_ownership_timer, UINT ownership_timer_ms,
				UINT reconcile_timer_id, UINT ownership_timer_id)
{
	WNDCLASSW window_class = {0};
	window_class.lpfnWndProc = raw_input_window_proc;
	window_class.hInstance = instance;
	window_class.lpszClassName = class_name;

	if (!RegisterClassW(&window_class))
		return NULL;

	HWND window =
		CreateWindowExW(0, class_name, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL,
				instance, NULL);
	if (!window) {
		UnregisterClassW(class_name, instance);
		return NULL;
	}

	SetWindowLongPtrW(window, GWLP_USERDATA,
			  (LONG_PTR)&(struct raw_input_window_config){
				  .proc = proc,
				  .instance = instance,
				  .class_name = class_name,
				  .has_reconcile_timer = has_reconcile_timer,
				  .has_ownership_timer = has_ownership_timer,
				  .reconcile_timer_id = reconcile_timer_id,
				  .reconcile_timer_ms = reconcile_timer_ms,
				  .ownership_timer_id = ownership_timer_id,
				  .ownership_timer_ms = ownership_timer_ms,
			  });

	if (has_reconcile_timer && reconcile_timer_ms > 0) {
		SetTimer(window, reconcile_timer_id, reconcile_timer_ms, NULL);
	}
	if (has_ownership_timer && ownership_timer_ms > 0) {
		SetTimer(window, ownership_timer_id, ownership_timer_ms, NULL);
	}

	g_raw_window.window = window;
	g_raw_window.thread_id = GetCurrentThreadId();
	return window;
}

void raw_input_window_destroy(HWND window)
{
	if (!window)
		return;

	if (g_raw_window.window == window) {
		if (g_raw_window.thread_id == GetCurrentThreadId()) {
			LONG_PTR user_data = GetWindowLongPtrW(window, GWLP_USERDATA);
			if (user_data) {
				struct raw_input_window_config *config =
					(struct raw_input_window_config *)user_data;
				if (config->has_reconcile_timer)
					KillTimer(window, config->reconcile_timer_id);
				if (config->has_ownership_timer)
					KillTimer(window, config->ownership_timer_id);
			}
		}
		DestroyWindow(window);
		g_raw_window.window = NULL;
		g_raw_window.thread_id = 0;
	} else {
		DestroyWindow(window);
	}
}

void raw_input_window_run(HWND window, DWORD poll_ms)
{
	MSG message;
	while (MsgWaitForMultipleObjectsEx(0, NULL, poll_ms, QS_ALLINPUT,
					   MWMO_INPUTAVAILABLE) != WAIT_TIMEOUT) {
		while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE)) {
			if (message.message == WM_QUIT)
				return;
			TranslateMessage(&message);
			DispatchMessageW(&message);
		}
	}
}

void raw_input_window_quit(HWND window, DWORD thread_id)
{
	if (window && IsWindow(window))
		PostMessageW(window, WM_CLOSE, 0, 0);
	PostThreadMessageW(thread_id, WM_QUIT, 0, 0);
}
