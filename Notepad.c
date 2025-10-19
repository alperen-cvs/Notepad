#include "Resource.h"
#include "constants.h"
#include "app.h"

wchar_t* NOTEPAD_CLASSNAME = L"NotePad";
wchar_t* NOTEPAD_TITLE = L"Notepad";
LRESULT CALLBACK NotePadProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
HFONT hfont;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR cmdline, int nCmdshow) {

    WNDCLASSEXW wndclass = { sizeof(WNDCLASSEXW) }; // manually sets CBSIZE
    wndclass.hInstance = hInstance;
    wndclass.lpfnWndProc = NotePadProc;
    wndclass.hIcon = LoadIcon(NULL,IDI_SMALL);
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = NOTEPAD_CLASSNAME;
    wndclass.style = CS_VREDRAW | CS_HREDRAW;
    wndclass.hbrBackground = (HBRUSH)(GetStockObject(WHITE_BRUSH));
    wndclass.hIconSm = LoadIcon(hInstance, IDI_NOTEPAD);
 
    RegisterClassExW(&wndclass);
    if (!GetClassInfoExW(hInstance, NOTEPAD_CLASSNAME, &wndclass)) {
        CreateMessageBox(MB_OK | MB_ICONERROR, L"Error", L"Cannot register: %ls class", NOTEPAD_CLASSNAME);
        return SYS_EXIT_FAIL;
    }
    HWND main_hwnd = CreateWindowExW(
        0, NOTEPAD_CLASSNAME, NOTEPAD_TITLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        CW_USEDEFAULT, NULL, NULL, hInstance, NULL);
    if (!main_hwnd) {
        CreateMessageBox(MB_OK | MB_ICONERROR, L"Error", L"Cannot create window");
        return SYS_EXIT_FAIL;
    }

    RegisterHotKey(main_hwnd, HOTKEY_CTRL_A, MOD_CONTROL, 'A');
    RegisterHotKey(main_hwnd, HOTKEY_CTRL_T, MOD_CONTROL, 'T');
    RegisterHotKey(main_hwnd, HOTKEY_CTRL_S, MOD_CONTROL, 'S');

    ShowWindow(main_hwnd, SW_SHOW);
    UpdateWindow(main_hwnd);
    MSG message;
    while (GetMessageW(&message, NULL, 0, 0)) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return SYS_EXIT_SUCCESS;
}

LRESULT CALLBACK NotePadProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        CreateWidgets(hWnd);
        HWND line_edit_hwnd = GetDlgItem(hWnd, TAG_LINEEDIT);
        hfont = CreateFontW(-20, 0, 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE, TURKISH_CHARSET, OUT_TT_ONLY_PRECIS, CLIP_STROKE_PRECIS, PROOF_QUALITY, DEFAULT_PITCH, L"Arial");
        if (!hfont) {
            CreateMessageBox(MB_OK | MB_ICONERROR, L"Error", L"Cannot create font");
            SendMessage(hWnd, WM_DESTROY, 0, 0);
        }
        SendMessage(line_edit_hwnd, WM_SETFONT, (WPARAM)hfont, TRUE);
        break;
    case WM_DESTROY:
        UnregisterHotKey(hWnd, HOTKEY_CTRL_A);
        UnregisterHotKey(hWnd, HOTKEY_CTRL_T);
        if (hfont) {
            DeleteObject(hfont);
        }
        PostQuitMessage(0);
        return 0;
    case WM_HOTKEY:
        switch (LOWORD(wParam)) {
        case HOTKEY_CTRL_T:
            SetReadOnlyLineEdit(hWnd);
            break;
        case HOTKEY_CTRL_A:
            SendMessage(GetDlgItem(hWnd, TAG_LINEEDIT), EM_SETSEL, 0, -1); // ctrl-a
            break;
        case HOTKEY_CTRL_S:
            CreateFileDialog(hWnd);
            break;
        }
    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
    return 0;
}