#pragma once
#ifndef OPEN_FILE_HPP
#define OPEN_FILE_HPP

#include <windows.h>
#include <shellapi.h>
#include <string>
#include <gdiplus.h>

using namespace Gdiplus;

// 1. دالة مسبار لنقل ملف الصورة إلى حافظة النظام (Clipboard)
inline void CopyImageToClipboard(const wchar_t* imagePath) {
    Gdiplus::Bitmap bitmap(imagePath);
    if (bitmap.GetLastStatus() == Ok) {
        HBITMAP hBitmap = NULL;
        if (bitmap.GetHBITMAP(Color(255, 255, 255), &hBitmap) == Ok) {
            if (OpenClipboard(NULL)) {
                EmptyClipboard();
                SetClipboardData(CF_BITMAP, hBitmap);
                CloseClipboard();
            }
            DeleteObject(hBitmap);
        }
    }
}

// 2. هيكل معلومات الخدمة السحابية
struct CloudOption {
    const wchar_t* name;
    const wchar_t* url;
    const char* id; // مسار ملف الأيقونة
};

class OpenFileManager {
private:
    // المصفوفة مع المسارات والروابط
    static inline CloudOption options[] = {
        { L"Google Lens (مترجم الصور)", L"https://lens.google.com", "image/google-lens.png" },
        { L"Google Drive",              L"https://drive.google.com", "image/google-drive.png" },
        { L"Dropbox",                   L"https://www.dropbox.com", "image/dropbox.png" },
        { L"OneDrive",                  L"https://onedrive.live.com", "image/onedrive.png" },
        { L"Mega",                      L"https://mega.io", "image/mega.png" }
    };

    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
        const int numOptions = sizeof(options) / sizeof(options[0]);

        switch (msg) {
            case WM_CREATE: {
                int startY = 20;
                for (int i = 0; i < numOptions; ++i) {
                    CreateWindowW(
                        L"BUTTON", options[i].name,
                        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
                        25, startY, 240, 38,
                        hwnd, (HMENU)(INT_PTR)(2000 + i),
                        ((LPCREATESTRUCT)lp)->hInstance, NULL
                    );
                    startY += 48;
                }
                break;
            }
            case WM_DRAWITEM: {
                LPDRAWITEMSTRUCT pDis = (LPDRAWITEMSTRUCT)lp;
                if (pDis->CtlType == ODT_BUTTON) {
                    int index = pDis->CtlID - 2000;
                    if (index >= 0 && index < numOptions) {
                        HDC hdc = pDis->hDC;
                        Graphics graphics(hdc);
                        graphics.SetSmoothingMode(SmoothingModeAntiAlias);

                        RECT rc = pDis->rcItem;
                        float btnX = 0;
                        float btnY = 0;
                        float btnWidth = (float)(rc.right - rc.left);
                        float btnHeight = (float)(rc.bottom - rc.top);

                        BOOL isClicked = (pDis->itemState & ODS_SELECTED);
                        SolidBrush bgBrush(Color(255, isClicked ? 235 : 255, isClicked ? 235 : 255, isClicked ? 235 : 255));
                        Pen borderPen(Color(255, 203, 213, 225), 1.5f);

                        graphics.FillRectangle(&bgBrush, btnX, btnY, btnWidth, btnHeight);
                        graphics.DrawRectangle(&borderPen, btnX, btnY, btnWidth - 1, btnHeight - 1);

                        // رسم الأيقونة باستخدام GDI+
                        if (options[index].id) {
                            std::string pathStr(options[index].id);
                            std::wstring wPath(pathStr.begin(), pathStr.end());
                            Gdiplus::Image img(wPath.c_str());
                            if (img.GetLastStatus() == Ok) {
                                float imgSize = 22.0f;
                                float imgX = btnX + 12.0f;
                                float imgY = btnY + (btnHeight - imgSize) / 2.0f;
                                graphics.DrawImage(&img, imgX, imgY, imgSize, imgSize);
                            }
                        }

                        // كتابة النص
                        FontFamily fontFamily(L"Segoe UI");
                        Font font(&fontFamily, 11, FontStyleBold, UnitPixel);

                        StringFormat stringFormat;
                        stringFormat.SetAlignment(StringAlignmentNear);
                        stringFormat.SetLineAlignment(StringAlignmentCenter);

                        SolidBrush textBrush(Color(255, 30, 41, 59));
                        RectF rectText(btnX + 44.0f, btnY, btnWidth - 44.0f, btnHeight);
                        graphics.DrawString(options[index].name, -1, &font, rectText, &stringFormat, &textBrush);
                    }
                    return TRUE;
                }
                break;
            }
            case WM_COMMAND: {
                int id = LOWORD(wp);
                int index = id - 2000;

                if (index >= 0 && index < numOptions) {
                    // إذا كان الخيار هو Google Lens
                    if (index == 0) {
                        // نسخ الصورة الملتقطة للحافظة أولاً
                        CopyImageToClipboard(L"captured.png");
                    }

                    // فتح الرابط بالمتصفح الافتراضي
                    ShellExecuteW(NULL, L"open", options[index].url, NULL, NULL, SW_SHOWNORMAL);
                    DestroyWindow(hwnd);
                }
                break;
            }
            case WM_CLOSE:
                DestroyWindow(hwnd);
                break;
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

public:
    static void Show(HINSTANCE hInstance, HWND parent) {
        const wchar_t* className = L"OpenFileManagerClass";
        WNDCLASSEXW wc = { 0 };
        wc.cbSize = sizeof(WNDCLASSEXW);
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = hInstance;
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        wc.lpszClassName = className;
        RegisterClassExW(&wc);

        int numOptions = sizeof(options) / sizeof(options[0]);
        int windowHeight = (numOptions * 48) + 60;

        HWND hwnd = CreateWindowExW(
            WS_EX_DLGMODALFRAME | WS_EX_TOPMOST,
            className, L"Open Cloud & Tools",
            WS_POPUP | WS_CAPTION | WS_SYSMENU,
            CW_USEDEFAULT, CW_USEDEFAULT, 300, windowHeight,
            parent, NULL, hInstance, NULL
        );

        ShowWindow(hwnd, SW_SHOWNORMAL);
        UpdateWindow(hwnd);
    }
};

#endif
