#pragma once

#include <stdbool.h>
#include <windows.h>

/* Cria uma janela de mensagem (HWND_MESSAGE) para receber eventos de
 * Raw Input. A janela permanece invisível e não tem título. */
HWND raw_input_window_create(WNDPROC proc, HINSTANCE instance);

/* Como raw_input_window_create, mas com timers opcionais de reconciliação
 * e propriedade. */
HWND raw_input_window_create_ex(WNDPROC proc, HINSTANCE instance, LPCWSTR class_name,
				bool has_reconcile_timer, UINT reconcile_timer_ms,
				bool has_ownership_timer, UINT ownership_timer_ms,
				UINT reconcile_timer_id, UINT ownership_timer_id);

/* Destroi a janela criada por raw_input_window_create. */
void raw_input_window_destroy(HWND window);

/* Registra um dispositivo Raw Input (uso: teclado 0x01/0x06, mouse 0x01/0x02). */
bool raw_input_window_register_device(HWND window, UINT usage_page, UINT usage,
				      DWORD flags);

/* Remove o registro de um dispositivo Raw Input. */
bool raw_input_window_unregister_device(UINT usage_page, UINT usage);

/* Consulta se um dispositivo Raw Input está registrado e, se sim, preenche
 * result com seus dados. Retorna false em falha de API. */
bool raw_input_window_query_registered(UINT usage_page, UINT usage,
				       RAWINPUTDEVICE *result, bool *found);

/* Executa o loop de mensagens da janela. Retorna quando WM_QUIT é recebido.
 * poll_ms é o tempo de espera entre verificações de mensagens. */
void raw_input_window_run(HWND window, DWORD poll_ms);

/* Envia WM_QUIT para a thread da janela, solicitando encerramento. */
void raw_input_window_quit(HWND window, DWORD thread_id);
