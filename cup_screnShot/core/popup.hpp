#pragma once
#include <windows.h>
#include <gdiplus.h>

using namespace Gdiplus;

// دالة استقبال معالجة رسائل النافذة المنبثقة
inline LRESULT CALLBACK PopupWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {

        case WM_ERASEBKGND:
            return 1; // منع الوميض

        // معالجة الضغط داخل النافذة المنبثقة (مثلاً زر الإغلاق)
        case WM_LBUTTONDOWN: {
            int xPos = LOWORD(lParam);
            int yPos = HIWORD(lParam);

            // زر Confirm / Close داخل النافذة المنبثقة (موقعه مثلاً X: 120-280, Y: 180-220)
            if (xPos >= 120 && xPos <= 280 && yPos >= 180 && yPos <= 220) {
                DestroyWindow(hwnd);
                return 0;
            }
            return 0;
        }

        // رسم محتوى النافذة المنبثقة بـ GDI+
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT clientRect;
            GetClientRect(hwnd, &clientRect);
            int width = clientRect.right - clientRect.left;
            int height = clientRect.bottom - clientRect.top;

            // 1. Double Buffer
            HDC memDC = CreateCompatibleDC(hdc);
            HBITMAP hbmMem = CreateCompatibleBitmap(hdc, width, height);
            HANDLE hOldBm = SelectObject(memDC, hbmMem);

            // 2. رسم الخلفية الداكنة/الرمادية الفخمة
            Graphics graphics(memDC);
            graphics.SetSmoothingMode(SmoothingModeAntiAlias);

            SolidBrush bgBrush(Color(255, 245, 245, 247)); // خلفية فاتحة هادئة #f5f5f7
            graphics.FillRectangle(&bgBrush, 0, 0, width, height);

            // 3. كتابة العنوان الرئيسي للبطاقة
            FontFamily fontFamily(L"Segoe UI");
            Font titleFont(&fontFamily, 16, FontStyleBold, UnitPixel);
            SolidBrush textBrush(Color(255, 30, 30, 30));

            RectF titleRect(20, 30, (REAL)width - 40, 40);
            graphics.DrawString(L"Action Completed!", -1, &titleFont, titleRect, NULL, &textBrush);

            // 4. كتابة الوصف أو التعليمات
            Font descFont(&fontFamily, 12, FontStyleRegular, UnitPixel);
            SolidBrush descBrush(Color(255, 100, 100, 100));
            RectF descRect(20, 70, (REAL)width - 40, 60);
            graphics.DrawString(L"The background task has been initiated successfully.\nYou can now close this panel.", -1, &descFont, descRect, NULL, &descBrush);

            // 5. رسم زر الإغلاق/التأكيد الداخلي (Close Button)
            SolidBrush btnBrush(Color(255, 51, 51, 51));
            graphics.FillRectangle(&btnBrush, 120, 180, 160, 40);

            Font btnFont(&fontFamily, 12, FontStyleBold, UnitPixel);
            SolidBrush btnTextBrush(Color(255, 255, 255, 255));
            StringFormat format;
            format.SetAlignment(StringAlignmentCenter);
            format.SetLineAlignment(StringAlignmentCenter);

            RectF btnRect(120, 180, 160, 40);
            graphics.DrawString(L"Done", -1, &btnFont, btnRect, &format, &btnTextBrush);

            // 6. نقل الرسم للشاشة والتنظيف
            BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);

            SelectObject(memDC, hOldBm);
            DeleteObject(hbmMem);
            DeleteDC(memDC);

            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

inline void showActionPopup(HWND hParentWnd, HINSTANCE hInstance) {
    const wchar_t POPUP_CLASS[] = L"ActionPopupWindowClass";

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = PopupWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = POPUP_CLASS;
    wc.hbrBackground = NULL;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassExW(&wc);

    // تحديد مكان ظهور النافذة المنبثقة في منتصف الشاشة تقريباً
    HWND hPopup = CreateWindowExW(
        WS_EX_DLGMODALFRAME,
        POPUP_CLASS,
        L"Start Action Window",
        WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 280,
        hParentWnd, NULL, hInstance, NULL
    );

    EnableWindow(hParentWnd, FALSE); // تعطيل الرئيسية (Modal)

    MSG msg = {};
    while (IsWindow(hPopup) && GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    EnableWindow(hParentWnd, TRUE); // إعادة تفعيل النافذة الرئيسية عند إغلاق المنبثقة
    SetForegroundWindow(hParentWnd);
}
