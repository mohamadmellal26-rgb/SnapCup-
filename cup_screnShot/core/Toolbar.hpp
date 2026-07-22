#ifndef TOOLBAR_HPP
#define TOOLBAR_HPP

#include <windows.h>
#include <gdiplus.h>
#include <string>

using namespace Gdiplus;

// تعريف الـ enum بحراسة صارمة لمنع ازدواجية التعريف
#ifndef SNIPPING_MODE_ENUM
#define SNIPPING_MODE_ENUM
enum SnippingMode {
    MODE_RECTANGLE,
    MODE_FREEHAND
};
#endif

class SnipperToolbar {
public:
    static LRESULT CALLBACK ToolbarProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);

    static HWND CreateToolbar(HINSTANCE hInstance, HWND parent) {
        const wchar_t* tbClassName = L"SnipperToolbarClass";
        WNDCLASSEXW wc = {sizeof(WNDCLASSEXW), CS_HREDRAW | CS_VREDRAW, ToolbarProc, 0, 0, hInstance, NULL, LoadCursor(NULL, IDC_HAND), NULL, NULL, tbClassName, NULL};
        RegisterClassExW(&wc);

        int screenW = GetSystemMetrics(SM_CXSCREEN);
        return CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
            tbClassName, L"",
            WS_POPUP | WS_VISIBLE,
            (screenW / 2) - 80, 20, 160, 45,
            parent, NULL, hInstance, NULL
        );
    }
};

#endif
