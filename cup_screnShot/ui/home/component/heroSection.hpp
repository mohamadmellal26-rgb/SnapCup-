#pragma once
#include <windows.h>
#include <gdiplus.h>

using namespace Gdiplus;

// دالة لرسم قسم الـ Hero في منتصف/منتصف-أعلى النافذة
inline void heroSection(HWND hwnd, HDC hdc) {
    RECT rect;
    GetClientRect(hwnd, &rect);

    // 1. تحديد أبعاد وموقع قسم الـ Hero (تحت الهيدر الذي ارتفاعه 60px)
    int topOffset = 60;
    int heroHeight = 220; // ارتفاع قسم الـ Hero
    RECT heroRect = {0, topOffset, rect.right, topOffset + heroHeight};

    // 2. رسم خلفية قسم الـ Hero
    HBRUSH hHeroBrush = CreateSolidBrush(RGB(51, 51, 51));
    FillRect(hdc, &heroRect, hHeroBrush);
    DeleteObject(hHeroBrush);

    // -------------------------------------------------------------
    // 3. رسم الصورة في الجهة اليمنى (Right Side Image)
    // -------------------------------------------------------------
    Graphics graphics(hdc);
    Image heroImage(L"image/hero_illustration.png");

    if (heroImage.GetLastStatus() == Ok) {
        int imgWidth = 160;  // عرض الصورة
        int imgHeight = 160; // ارتفاع الصورة

        // موقع ثابت واحد في أقصى اليمين
        int imgX = rect.right - imgWidth - 40;
        int imgY = topOffset + (heroHeight - imgHeight) / 2;

        graphics.DrawImage(&heroImage, imgX, imgY, imgWidth, imgHeight);
    }

    // -------------------------------------------------------------
    // 4. كتابة النصوص في الجهة اليسرى
    // -------------------------------------------------------------
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255)); // أبيض ناصع

    HFONT hTitleFont = CreateFontW(
        36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, ANSI_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI"
    );
    HFONT hOldFont = (HFONT)SelectObject(hdc, hTitleFont);

    RECT titleRect = {40, topOffset + 35, rect.right - 220, topOffset + 85};
    DrawTextW(hdc, L"Capture Your Screen Instantly", -1, &titleRect, DT_LEFT | DT_SINGLELINE);

    SetTextColor(hdc, RGB(180, 189, 196)); // رمادي فاتح

    HFONT hSubFont = CreateFontW(
        18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI"
    );
    SelectObject(hdc, hSubFont);

    RECT subTitleRect = {40, topOffset + 90, rect.right - 220, topOffset + 170};
    DrawTextW(hdc, L"High-quality modular screen capture tool built natively with C++ & Win32 API.", -1, &subTitleRect, DT_LEFT | DT_WORDBREAK);

    SelectObject(hdc, hOldFont);
    DeleteObject(hTitleFont);
    DeleteObject(hSubFont);

    // 5. رسم خط فاصل أسفل قسم الـ Hero
    RECT lineRect = {0, topOffset + heroHeight - 1, rect.right, topOffset + heroHeight};
    HBRUSH hLineBrush = CreateSolidBrush(RGB(52, 73, 94));
    FillRect(hdc, &lineRect, hLineBrush);
    DeleteObject(hLineBrush);
}
