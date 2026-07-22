#pragma once
#ifndef ADVANCED_SNIPPER_HPP
#define ADVANCED_SNIPPER_HPP

#include <windows.h>
#include <gdiplus.h>
#include <vector>
#include <algorithm>
#include <string>

enum SnippingMode { MODE_RECTANGLE, MODE_FREEHAND };

using namespace Gdiplus;

class AdvancedSnipper {
private:
    static inline bool selecting = false;
    static inline POINT ptStart = {0, 0}, ptEnd = {0, 0}, mousePos = {0, 0};
    static inline HBITMAP hScreenBmp = NULL;
    static inline float zoomFactor = 1.0f;
    static inline SnippingMode currentMode = MODE_RECTANGLE;
    static inline std::vector<POINT> freehandPoints;

    // الحصول على CLSID الخاص بالـ PNG باستخدام CLSID{} الصريحة لمنع أخطاء الـ Linker
    static CLSID GetEncoderClsid() {
        UINT num = 0, size = 0;
        GetImageEncodersSize(&num, &size);
        std::vector<BYTE> buffer(size);
        auto info = reinterpret_cast<ImageCodecInfo*>(buffer.data());
        GetImageEncoders(num, size, info);
        for (UINT i = 0; i < num; ++i) {
            if (wcscmp(info[i].MimeType, L"image/png") == 0) return info[i].Clsid;
        }
        return CLSID{};
    }

    static void SaveSelection(const wchar_t* path) {
        int w = GetSystemMetrics(SM_CXSCREEN), h = GetSystemMetrics(SM_CYSCREEN);
        Bitmap screenBmp(hScreenBmp, NULL);
        CLSID pngClsid = GetEncoderClsid();

        if (currentMode == MODE_RECTANGLE) {
            int x = std::min(ptStart.x, ptEnd.x), y = std::min(ptStart.y, ptEnd.y);
            int sw = abs(ptEnd.x - ptStart.x), sh = abs(ptEnd.y - ptStart.y);

            if (sw > 0 && sh > 0) {
                Bitmap cropped(sw, sh, PixelFormat32bppARGB);
                Graphics g(&cropped);
                g.DrawImage(&screenBmp, 0, 0, x, y, sw, sh, UnitPixel);
                cropped.Save(path, &pngClsid, NULL);
            }
        }
        else if (currentMode == MODE_FREEHAND && freehandPoints.size() > 2) {
            int minX = w, minY = h, maxX = 0, maxY = 0;
            for (auto& p : freehandPoints) {
                minX = std::min(minX, (int)p.x); minY = std::min(minY, (int)p.y);
                maxX = std::max(maxX, (int)p.x); maxY = std::max(maxY, (int)p.y);
            }
            int sw = maxX - minX, sh = maxY - minY;

            if (sw > 10 && sh > 10) {
                Bitmap cropped(sw, sh, PixelFormat32bppARGB);
                Graphics g(&cropped);
                g.Clear(Color(0, 0, 0, 0));
                g.SetSmoothingMode(SmoothingModeAntiAlias);

                std::vector<PointF> pathPts;
                for (auto& p : freehandPoints) pathPts.push_back(PointF((REAL)(p.x - minX), (REAL)(p.y - minY)));

                GraphicsPath clipPath;
                clipPath.AddLines(pathPts.data(), (INT)pathPts.size());
                clipPath.CloseFigure();

                g.SetClip(&clipPath);
                g.DrawImage(&screenBmp, 0, 0, minX, minY, sw, sh, UnitPixel);
                cropped.Save(path, &pngClsid, NULL);
            }
        }
    }

    static LRESULT CALLBACK HookProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
        switch (msg) {
            case WM_CREATE: {
                int w = GetSystemMetrics(SM_CXSCREEN), h = GetSystemMetrics(SM_CYSCREEN);
                HDC hdc = GetDC(NULL), hdcMem = CreateCompatibleDC(hdc);
                hScreenBmp = CreateCompatibleBitmap(hdc, w, h);
                HBITMAP hOld = (HBITMAP)SelectObject(hdcMem, hScreenBmp);
                BitBlt(hdcMem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
                SelectObject(hdcMem, hOld); DeleteDC(hdcMem); ReleaseDC(NULL, hdc);
                return 0;
            }
            case WM_ERASEBKGND: return 1;

            case WM_MOUSEWHEEL:
                zoomFactor = std::clamp(zoomFactor + (GET_WHEEL_DELTA_WPARAM(wp) > 0 ? 0.2f : -0.2f), 1.0f, 3.0f);
                InvalidateRect(hwnd, NULL, FALSE);
                return 0;

            case WM_RBUTTONDOWN:
                currentMode = (currentMode == MODE_RECTANGLE) ? MODE_FREEHAND : MODE_RECTANGLE;
                InvalidateRect(hwnd, NULL, FALSE);
                return 0;

            case WM_LBUTTONDOWN: {
                selecting = true;
                int w = GetSystemMetrics(SM_CXSCREEN), h = GetSystemMetrics(SM_CYSCREEN);
                int ax = (int)((LOWORD(lp) - w/2) / zoomFactor + w/2);
                int ay = (int)((HIWORD(lp) - h/2) / zoomFactor + h/2);
                ptStart = ptEnd = {ax, ay};
                freehandPoints = {ptStart};
                return 0;
            }
            case WM_MOUSEMOVE:
                mousePos = {LOWORD(lp), HIWORD(lp)};
                if (selecting) {
                    int w = GetSystemMetrics(SM_CXSCREEN), h = GetSystemMetrics(SM_CYSCREEN);
                    ptEnd = {(int)((mousePos.x - w/2) / zoomFactor + w/2), (int)((mousePos.y - h/2) / zoomFactor + h/2)};
                    if (currentMode == MODE_FREEHAND) freehandPoints.push_back(ptEnd);
                }
                InvalidateRect(hwnd, NULL, FALSE);
                return 0;

            case WM_LBUTTONUP:
                if (selecting) {
                    selecting = false;
                    SaveSelection(L"screenshot_output.png");
                    DestroyWindow(hwnd);
                }
                return 0;

            case WM_KEYDOWN:
                if (wp == VK_ESCAPE) DestroyWindow(hwnd);
                return 0;

            case WM_DESTROY:
                if (hScreenBmp) DeleteObject(hScreenBmp);
                PostQuitMessage(0);
                return 0;

            case WM_PAINT: {
                PAINTSTRUCT ps;
                HDC hdc = BeginPaint(hwnd, &ps);
                int w = GetSystemMetrics(SM_CXSCREEN), h = GetSystemMetrics(SM_CYSCREEN);

                HDC memDC = CreateCompatibleDC(hdc);
                HBITMAP hbmMem = CreateCompatibleBitmap(hdc, w, h);
                HBITMAP hOldBmp = (HBITMAP)SelectObject(memDC, hbmMem);

                Graphics g(memDC);
                g.SetSmoothingMode(SmoothingModeAntiAlias);

                Bitmap screenBmp(hScreenBmp, NULL);
                if (zoomFactor > 1.0f) {
                    float srcW = w / zoomFactor, srcH = h / zoomFactor;
                    float srcX = std::clamp(mousePos.x - srcW / 2.0f, 0.0f, w - srcW);
                    float srcY = std::clamp(mousePos.y - srcH / 2.0f, 0.0f, h - srcH);
                    g.DrawImage(&screenBmp, RectF(0, 0, (REAL)w, (REAL)h), RectF(srcX, srcY, srcW, srcH), UnitPixel);
                } else {
                    g.DrawImage(&screenBmp, 0, 0, w, h);
                }

                SolidBrush darkBrush(Color(100, 0, 0, 0));
                Pen bluePen(Color(255, 0, 120, 215), 2.0f);

                if (currentMode == MODE_RECTANGLE && selecting) {
                    int x = std::min(ptStart.x, ptEnd.x), y = std::min(ptStart.y, ptEnd.y);
                    int sw = abs(ptEnd.x - ptStart.x), sh = abs(ptEnd.y - ptStart.y);
                    g.DrawRectangle(&bluePen, x, y, sw, sh);
                } else if (currentMode == MODE_FREEHAND && freehandPoints.size() > 1) {
                    std::vector<PointF> pts;
                    for (auto& p : freehandPoints) pts.push_back(PointF((REAL)p.x, (REAL)p.y));
                    g.DrawLines(&bluePen, pts.data(), (INT)pts.size());
                }

                Font font(L"Segoe UI", 11, FontStyleBold);
                SolidBrush textBrush(Color(255, 255, 255, 255));
                std::wstring status = (currentMode == MODE_RECTANGLE) ? L"Mode: Rectangle (Right Click to Change)" : L"Mode: Freehand (Right Click to Change)";
                g.DrawString(status.c_str(), -1, &font, PointF(15, 15), &textBrush);

                BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                SelectObject(memDC, hOldBmp); DeleteObject(hbmMem); DeleteDC(memDC);
                EndPaint(hwnd, &ps);
                return 0;
            }
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

public:
    static void Run(HINSTANCE hInstance) {
        WNDCLASSEXW wc = {sizeof(WNDCLASSEXW), CS_HREDRAW | CS_VREDRAW, HookProc, 0, 0, hInstance, NULL, LoadCursor(NULL, IDC_CROSS), NULL, NULL, L"SnipperClass", NULL};
        RegisterClassExW(&wc);

        CreateWindowExW(
            WS_EX_TOPMOST, L"SnipperClass", L"",
            WS_POPUP | WS_VISIBLE,
            0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN),
            NULL, NULL, hInstance, NULL
        );

        MSG msg;
        while (GetMessage(&msg, NULL, 0, 0)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
};

#endif
