#pragma once
#include <stdarg.h>
#include <stdio.h>
#include <windows.h>
#define UNICODE  1
int toggle = 0;
void CreateMessageBox(int nBox, wchar_t* title, wchar_t* message, ...) {
    va_list args;
    va_start(args, message);
    wchar_t text_buffer[2096];
    vswprintf(text_buffer, sizeof(text_buffer), message, args);
    MessageBoxW(NULL, text_buffer, title, nBox);
    va_end(args);
}

void CreateWidgets(HWND main_hwnd) {
    RECT rectangle = { 0 };
    GetWindowRect(main_hwnd, &rectangle); 
    HWND line_edit = CreateWindow(TEXT("EDIT"), TEXT("Text random"), WS_CHILD | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | WS_VISIBLE, 0, 0, rectangle.right, rectangle.bottom, main_hwnd, (HMENU)TAG_LINEEDIT, (HINSTANCE)GetWindowLongPtr(main_hwnd, GWLP_HINSTANCE),NULL);
    if (!line_edit) {
        CreateMessageBox(MB_OK | MB_ICONERROR, TEXT("Error"), TEXT("Cannot create line edit box!!"));
        SendMessage(main_hwnd, WM_DESTROY, 0, 0);
        return;
    }
}

void SetReadOnlyLineEdit(HWND hwnd) {
    HWND linedit_hwnd = GetDlgItem(hwnd, TAG_LINEEDIT);
    if (toggle) {
        SendMessage(linedit_hwnd, EM_SETREADONLY, TRUE, 0);
        HideCaret(linedit_hwnd);
    }
    else {
        SendMessage(linedit_hwnd, EM_SETREADONLY, FALSE, 0);
        ShowCaret(linedit_hwnd);
    }
    toggle = !toggle;
}

void CreateFileDialog(HWND hwnd) {
    
    OPENFILENAMEW fdialog = { sizeof(OPENFILENAMEW) };
    fdialog.hwndOwner = hwnd;
    fdialog.lpstrFilter = L"All Files\0*.*\0\0";
    fdialog.lpstrTitle = L"Choose fucking files";
    fdialog.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    fdialog.nFilterIndex = 1;
    fdialog.nMaxFile = 5;
    fdialog.lpstrInitialDir = NULL;
    GetOpenFileName(&fdialog);
}
