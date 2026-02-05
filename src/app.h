#pragma once
#include <windows.h>
#include <wrl.h>
#include "webView2/WebView2.h"
#include <shobjidl.h> 

using namespace Microsoft::WRL;

// Function declarations
LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
wchar_t* find_last_backslash(wchar_t* str);
void InitializeWebView(HWND hWnd);

// Shared global pointers (declared as extern)
extern ICoreWebView2Controller* webviewController;
extern ICoreWebView2* webviewWindow;