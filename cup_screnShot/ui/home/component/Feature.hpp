#pragma once
#include <windows.h>
#include <gdiplus.h>

using namespace Gdiplus;

// دالة مساعدة لإنشاء مسار مستطيل بحواف دائرية
inline GraphicsPath* CreateRoundedRectPath(REAL x, REAL y, REAL width, REAL height, REAL radius) {
    GraphicsPath* path = new GraphicsPath();
    REAL diameter = radius * 2.0f;

    // الزاوية العلوية اليسرى
    path->AddArc(x, y, diameter, diameter, 180.0f, 90.0f);
    // الزاوية العلوية اليمنى
    path->AddArc(x + width - diameter, y, diameter, diameter, 270.0f, 90.0f);
    // الزاوية السفلية اليمنى
    path->AddArc(x + width - diameter, y + height - diameter, diameter, diameter, 0.0f, 90.0f);
    // الزاوية السفلية اليسرى
    path->AddArc(x, y + height - diameter, diameter, diameter, 90.0f, 90.0f);

    path->CloseFigure();
    return path;
}

// دالة رسم زر الوظيفة الرئيسي
inline void featureSection(HWND hwnd, HDC hdc) {
    // 1. تحديد موقع وأبعاد الزر ونصف قطر الانحناء (Border Radius)
    REAL btnX = 40.0f;
    REAL btnY = 260.0f;
    REAL btnWidth = 160.0f;
    REAL btnHeight = 40.0f;
    REAL borderRadius = 10.0f; // 👈 هنا تترجم درجة الـ Border Radius

    // 2. محرك الرسم GDI+ مع تفعيل التنعيم (Anti-aliasing)
    Graphics graphics(hdc);
    graphics.SetSmoothingMode(SmoothingModeAntiAlias);

    SolidBrush btnBrush(Color(255, 51, 51, 51));                // خلفية الزر الرمادية #333333
    Pen btnBorderPen(Color(255, 245, 158, 11), 2.0f);            // إطار أصفر دافئ #f59e0b

    // 3. إنشاء مسار الحواف الدائرية
    GraphicsPath* btnPath = CreateRoundedRectPath(btnX, btnY, btnWidth, btnHeight, borderRadius);

    // 4. تعبئة خلفية الزر ورسم الإطار الأصفر بحواف دائرية
    graphics.FillPath(&btnBrush, btnPath);
    graphics.DrawPath(&btnBorderPen, btnPath);

    // 5. كتابة النص في منتصف الزر
    FontFamily fontFamily(L"Segoe UI");
    Font font(&fontFamily, 12, FontStyleBold, UnitPixel);
    SolidBrush textBrush(Color(255, 255, 255, 255));

    StringFormat format;
    format.SetAlignment(StringAlignmentCenter);
    format.SetLineAlignment(StringAlignmentCenter);

    RectF rectBtn(btnX, btnY, btnWidth, btnHeight);
    graphics.DrawString(L"Start Action", -1, &font, rectBtn, &format, &textBrush);

    // 6. تنظيف الذاكرة
    delete btnPath;
}
