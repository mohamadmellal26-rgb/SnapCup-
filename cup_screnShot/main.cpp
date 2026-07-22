#include <windows.h>
#include <gdiplus.h>
#include "resource/resource.h" // تضمين الموارد للحصول على IDI_MY_ICON
#include "ui/home/home.hpp"

#pragma comment(lib, "gdiplus.lib")

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // 1. تهيئة محرك GDI+
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    // 2. تشغيل النافذة الرئيسية وتمرير hInstance
    home(hInstance);

    // 3. إغلاق محرك GDI+ عند الخروج
    Gdiplus::GdiplusShutdown(gdiplusToken);

    return 0;
}
