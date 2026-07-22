#pragma once
#include <windows.h>
#include <gdiplus.h>

#pragma comment(lib, "gdiplus.lib")

using namespace Gdiplus;

// دالة لرسم الهيدر الرسومي داخل النافذة
inline void drawGraphicalHeader(HWND hwnd, HDC hdc) {
    RECT rect;
    GetClientRect(hwnd, &rect); // جلب أبعاد النافذة الحالية

    // 1. تحديد أبعاد الهيدر (الشريط العلوي)
    int headerHeight = 60;
    RECT headerRect = {0, 0, rect.right, headerHeight};

    // 2. رسم خلفية الهيدر
    HBRUSH hHeaderBrush = CreateSolidBrush(RGB(51, 51, 51));
    FillRect(hdc, &headerRect, hHeaderBrush);
    DeleteObject(hHeaderBrush);

    // 3. رسم النص داخل الهيدر
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(236, 240, 241));

    HFONT hFont = CreateFontW(30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, ANSI_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                              DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);

    RECT textRect = {20, 0, rect.right - 100, headerHeight};
    DrawTextW(hdc, L"SCREEN Sop", -1, &textRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hdc, hOldFont);
    DeleteObject(hFont);

    // 4. رسم أيقونة الـ PNG الشفافة باستخدام GDI+ المفتوح اصلاً
    Graphics graphics(hdc);
    Image pImage(L"image/screenshot.png");

    if (pImage.GetLastStatus() == Ok) {
        int iconSize = 32;
        int iconX = rect.right - 45;               // مسافة ثابتة من اليمين
        int iconY = (headerHeight - iconSize) / 2; // توسيط عمودي

        graphics.DrawImage(&pImage, iconX, iconY, iconSize, iconSize);
    }

    // 5. رسم خط فاصل أسفل الهيدر
    RECT shadowRect = {0, headerHeight - 2, rect.right, headerHeight};
    HBRUSH hShadowBrush = CreateSolidBrush(RGB(236, 240, 241));
    FillRect(hdc, &shadowRect, hShadowBrush);
    DeleteObject(hShadowBrush);
}
