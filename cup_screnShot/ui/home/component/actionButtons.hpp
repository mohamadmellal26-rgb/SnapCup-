#pragma once
#include <windows.h>
#include <gdiplus.h>

using namespace Gdiplus;

inline void drawActionButtons(HWND hwnd, HDC hdc) {
    Graphics graphics(hdc);
    graphics.SetSmoothingMode(SmoothingModeAntiAlias);

    // أبعاد وموقع الزر
    float btnWidth  = 130.0f;
    float btnHeight = 40.0f;
    float btnY      = 400.0f;
    float btnX      = 300.0f;

    // رسم خلفية وإطار الزر
    SolidBrush secondaryBrush(Color(255, 255, 255, 255));
    Pen borderPen(Color(255, 203, 213, 225), 1.5f);

    graphics.FillRectangle(&secondaryBrush, btnX, btnY, btnWidth, btnHeight);
    graphics.DrawRectangle(&borderPen, btnX, btnY, btnWidth, btnHeight);

    // كتابة النص داخل الزر
    FontFamily fontFamily(L"Segoe UI");
    Font font(&fontFamily, 11, FontStyleBold, UnitPixel);

    StringFormat stringFormat;
    stringFormat.SetAlignment(StringAlignmentCenter);
    stringFormat.SetLineAlignment(StringAlignmentCenter);

    SolidBrush darkTextBrush(Color(255, 30, 41, 59));
    RectF rectBtn(btnX, btnY, btnWidth, btnHeight);
    graphics.DrawString(L"Open File", -1, &font, rectBtn, &stringFormat, &darkTextBrush);
}
