#include "platform_win32.h"

LRESULT CALLBACK win32_process_message(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	switch (msg) {
	case WM_DESTROY:
		PostQuitMessage(0);
		return 1;
	case WM_CLOSE:
		//DestroyWindow(hWnd);
		return 0;
	case WM_ERASEBKGND:
	{
		return 1;
	}
	case WM_SIZE:
	{
		//RECT rect;
		//GetClientRect(hWnd, &rect);
		//int width = rect.right - rect.left;
		//int hight = rect.bottom - rect.top;
		// Handle window resizing if needed
		//int width = LOWORD(lParam);
		//int height = HIWORD(lParam);
		// You can add code here to handle the new size
		return 0;
	} break;
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
	case WM_KEYUP:
	case WM_SYSKEYUP:
	{
		// Handle keyboard input
				// You can add code here to process key events
		//return 0;
	} break;
	case WM_MOUSEMOVE:
	{
		// Handle mouse movement
		// You can add code here to process mouse movement
		int x_position = GET_X_LPARAM(lParam);
		int y_position = GET_Y_LPARAM(lParam);
		//return 0;
	} break;
	case WM_MOUSEWHEEL:
	{
		// Handle mouse wheel scrolling
		/*int delta = GET_WHEEL_DELTA_WPARAM(wParam);
		if (delta != 0) {
			// You can add code here to process mouse wheel scrolling
			// For example, you can scroll content or zoom in/out
			delta = delta < 0 ? -1 : 1; // Normalize the delta value
		}
		*/
	} break;
	case WM_LBUTTONDOWN:
	case WM_MBUTTONDOWN:
	case WM_NCRBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_MBUTTONUP:
	case WM_RBUTTONUP: {
		//bool pressed = msg == WM_LBUTTONDOWN || msg == WM_MBUTTONDOWN || msg == WM_RBUTTONDOWN;
	}break;
		
	}
	return DefWindowProcA(hWnd, msg, wParam, lParam);
}

bool PlatformStartup(platformState* state,
	const char* AppName,
	int x,
	int y,
	int width,
	int height,
	bool fullscreen
)
{
	state->InternalState = new InternalState();
	InternalState* internalState = (InternalState*)state->InternalState;
	internalState->hInstance = GetModuleHandle(NULL);
	HICON icon = LoadIcon(internalState->hInstance, IDI_APPLICATION);
	WNDCLASSA wc;
	//wc.cbSize = sizeof(WNDCLASSA);
	wc.style = CS_DBLCLKS; // Get double-clicks
	wc.lpfnWndProc = win32_process_message;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = internalState->hInstance;
	wc.hIcon = icon;
	//wc.hIconSm = icon;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW); // NULL; // Manage the cursor manually
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wc.lpszClassName = "SourceSpaceWindowClass";
	wc.lpszMenuName = 0;
	if (!RegisterClassA(&wc)) {
		MessageBoxA(NULL, "Failed to register window class", "Error", MB_ICONERROR | MB_OK);
		return false; // Registration failed
	}	
	int client_x = x;
	int client_y = y;
	int client_width = width;
	int client_height = height;

	int window_x = client_x;
	int window_y = client_y;
	int window_width = client_width;
	int window_height = client_height;

	// This is code from Copilot
	if (fullscreen) {
		// Get the primary monitor's dimensions
		HMONITOR hMonitor = MonitorFromWindow(NULL, MONITOR_DEFAULTTOPRIMARY);
		MONITORINFO mi;
		mi.cbSize = sizeof(MONITORINFO);
		GetMonitorInfoA(hMonitor, &mi);
		window_x = mi.rcMonitor.left;
		window_y = mi.rcMonitor.top;
		window_width = mi.rcMonitor.right - mi.rcMonitor.left;
		window_height = mi.rcMonitor.bottom - mi.rcMonitor.top;
	}

	int window_style = WS_OVERLAPPED | WS_SYSMENU | WS_CAPTION;
	int window_ex_style = WS_EX_APPWINDOW;

	window_style |= WS_MAXIMIZEBOX;
	window_style |= WS_MINIMIZEBOX;
	window_style != WS_THICKFRAME;

	RECT border_rect = { 0, 0, 0, 0 };
	if (fullscreen) {
		// No border in fullscreen mode
		border_rect = { 0, 0, 0, 0 };
	}
	else {
		// Calculate the border size for a normal window
		border_rect = { 0, 0, GetSystemMetrics(SM_CXFRAME), GetSystemMetrics(SM_CYFRAME) };
	}
	AdjustWindowRectEx(&border_rect, window_style, FALSE, window_ex_style);

	window_x += border_rect.left;
	window_y += border_rect.top;

	window_width += (border_rect.right - border_rect.left);
	window_height += (border_rect.bottom - border_rect.top);

	internalState->hWnd = CreateWindowExA(
		window_ex_style,
		"SourceSpaceWindowClass",
		AppName,
		window_style,
		window_x, window_y,
		window_width, window_height,
		NULL, NULL, internalState->hInstance, NULL
	);

	if (internalState->hWnd == NULL) {
		MessageBoxA(NULL, "Failed to create window", "Error", MB_ICONERROR | MB_OK);
		return false; // Window creation failed
	}
	bool should_active = true;
	if (fullscreen) {
		// Show the window maximized in fullscreen mode
		ShowWindow(internalState->hWnd, SW_SHOWMAXIMIZED);
	}
	else {
		// Show the window normally
		ShowWindow(internalState->hWnd, SW_SHOWNORMAL);
	}
	int show_window_command_flags = should_active ? SW_SHOW : SW_SHOWNOACTIVATE;
	ShowWindow(internalState->hWnd, show_window_command_flags);




	return true; // Startup successful
}

void PlatformShutdown(platformState* state) {
	if (state->InternalState) {
		InternalState* internalState = (InternalState*)state->InternalState;
		if (internalState->hWnd) {
			DestroyWindow(internalState->hWnd);
		}
		delete internalState;
		state->InternalState = nullptr;
	}
}

bool PlatformPumpMessage(platformState* state, const char* message, const char* title) {
	MSG msg;
	while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
		if (msg.message == WM_QUIT) {
			return false; // Exit the application
		}
		TranslateMessage(&msg);
		DispatchMessageA(&msg);
	}
	if (message && title) {
		MessageBoxA(NULL, message, title, MB_OK | MB_ICONINFORMATION);
	}
	return true; // Continue running
}

bool PlatformPumpMessage(platformState* state) {
	MSG msg;
	while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
		if (msg.message == WM_QUIT) {
			return false; // Exit the application
		}
		TranslateMessage(&msg);
		DispatchMessageA(&msg);
	}
	return true; // Continue running
}

void PlatformConsoleWrite(const char* message) {
	if (message) {
		OutputDebugStringA(message);
		WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), message, (DWORD)strlen(message), NULL, NULL);
	}
}