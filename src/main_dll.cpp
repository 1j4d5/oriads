#include "app.h"

extern "C" {
    __declspec(dllexport) void run_webview() {
        // SAGE GREEN REFERENCE HAHAHAHAHA
        SetCurrentProcessExplicitAppUserModelID(L"Sage.NeuralInterface.Alpha.v102");

        HINSTANCE hDll = GetModuleHandleW(L"app.dll");
        
        HICON hAppIcon = (HICON)LoadImageW(hDll, L"IDI_APP_ICON", IMAGE_ICON, 0, 0, LR_DEFAULTSIZE);

        wchar_t path[MAX_PATH];
        GetModuleFileNameW(hDll, path, MAX_PATH);
        wchar_t* lastSlash = find_last_backslash(path);
        if (lastSlash) *lastSlash = L'\0'; 
        lstrcatW(path, L"\\wv2_data");

        HINSTANCE hInst = GetModuleHandle(NULL);
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(WNDCLASSEX);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hIcon = hAppIcon;   
        wc.hIconSm = hAppIcon; 
        wc.lpszClassName = L"NeuralInterfaceWinClass"; // Use a unique class name
        RegisterClassExW(&wc);

        HWND hWnd = CreateWindowExW(
            0, L"NeuralInterfaceWinClass", L"Neural Interface", 
            WS_OVERLAPPEDWINDOW, 
            CW_USEDEFAULT, CW_USEDEFAULT, 1024, 768, 
            NULL, NULL, hInst, NULL
        );
        // some extra stuff mentioned in the manual
        if (hAppIcon) {
            SendMessage(hWnd, WM_SETICON, ICON_BIG, (LPARAM)hAppIcon);
            SendMessage(hWnd, WM_SETICON, ICON_SMALL, (LPARAM)hAppIcon);
        }

        ShowWindow(hWnd, SW_SHOW);

        CreateCoreWebView2EnvironmentWithOptions(nullptr, path, nullptr,
            Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
                [hWnd](HRESULT res, ICoreWebView2Environment* env) -> HRESULT {
                    if (FAILED(res)) return res;
                    env->CreateCoreWebView2Controller(hWnd,
                        Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                            [hWnd](HRESULT res, ICoreWebView2Controller* ctrl) -> HRESULT {
                                if (SUCCEEDED(res)) {
                                    webviewController = ctrl;
                                    webviewController->AddRef();
                                    webviewController->get_CoreWebView2(&webviewWindow);
                                    RECT b; GetClientRect(hWnd, &b);
                                    webviewController->put_Bounds(b);
                                    webviewWindow->NavigateToString(L"<html><body style='background:#050505;color:#87A96B;font-family:Consolas;'><h1>IDENTITY VERIFIED</h1></body></html>");
                                }
                                return S_OK;
                            }).Get());
                    return S_OK;
                }).Get());

        MSG msg;
        while (GetMessage(&msg, NULL, 0, 0)) { 
            TranslateMessage(&msg); 
            DispatchMessage(&msg); 
        }
    }
}