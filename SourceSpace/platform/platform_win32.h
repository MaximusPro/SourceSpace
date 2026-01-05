#pragma once
#include "platform.h"
#include <Windows.h>
#include <windowsx.h>


typedef struct InternalState {
	HINSTANCE hInstance; // Handle to the application instance
	HWND hWnd;           // Handle to the main window
} InternalState;

typedef struct platformState{
	void* InternalState;
} platformState;
LRESULT CALLBACK win32_process_message(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

bool PlatformStartup(platformState* state,
	const char* AppName,
	int x,
	int y,
	int width,
	int height,
	bool fullscreen
);

void PlatformShutdown(platformState* state);
bool PlatformPumpMessage(platformState* state);
bool PlatformPumpMessage(platformState* state, const char* message, const char* title);
void PlatformConsoleWrite(const char* messege);
