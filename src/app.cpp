#include "app.h"

// Defining the globals 
ICoreWebView2Controller* webviewController = nullptr;
ICoreWebView2* webviewWindow = nullptr;

wchar_t* find_last_backslash(wchar_t* str) {
    wchar_t* last = nullptr;
    while (*str) {
        if (*str == L'\\') last = str;
        str++;
    }
    return last;
}

LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_SIZE:
            if (webviewController) {
                RECT b; GetClientRect(hWnd, &b);
                webviewController->put_Bounds(b);
            }
            break;
        case WM_DESTROY: PostQuitMessage(0); break;
        default: return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}