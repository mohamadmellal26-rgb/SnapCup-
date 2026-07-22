#pragma once
#include <windows.h>
#include <cstdio>
#include "../../resource/resource.h"
#include "component/actionButtons.hpp"
#include "component/header.hpp"
#include "component/heroSection.hpp"
#include "component/Feature.hpp"

#include "../../core/popup.hpp"
#include "../../core/printer.hpp"
#include "../../core/AdvancedSnipper.hpp"
#include "../../core/openFille/openFille.hpp"

// دالة مخصصة لرسم خلفية شبكية بخطوط متقطعة
inline void drawGridBackground(HDC hdc, const RECT& rect, int spacing = 30) {
    HPEN hGridPen = CreatePen(PS_DASH, 1, RGB(220, 220, 220));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hGridPen);

    for (int y = rect.top; y < rect.bottom; y += spacing) {
        MoveToEx(hdc, rect.left, y, NULL);
        LineTo(hdc, rect.right, y);
    }

    for (int x = rect.left; x < rect.right; x += spacing) {
        MoveToEx(hdc, x, rect.top, NULL);
        LineTo(hdc, x, rect.bottom);
    }

    SelectObject(hdc, hOldPen);
    DeleteObject(hGridPen);
}

// دالة استقبال ومعالجة رسائل النافذة
inline LRESULT CALLBACK HomeWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {

        case WM_ERASEBKGND:
            return 1; // منع الوميض عند إعادة الرسم

        case WM_LBUTTONDOWN: {
            int xPos = LOWORD(lParam);
            int yPos = HIWORD(lParam);

            printf("Clicked at X: %d, Y: %d\n", xPos, yPos);

            HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtrW(hwnd, GWLP_HINSTANCE);

            // 🔴 زر Start Action (تشغيل أداة التحديد والقص المتقدمة)
            if (xPos >= 40 && xPos <= 200 && yPos >= 260 && yPos <= 300) {
                printf("Launching Advanced Snipping Tool...\n");

                ShowWindow(hwnd, SW_HIDE);
                AdvancedSnipper::Run(hInstance);
                ShowWindow(hwnd, SW_SHOW);

                showActionPopup(hwnd, hInstance);
                return 0;
            }

            // 🖨️ زر الطباعة
            if (xPos >= 220 && xPos <= 380 && yPos >= 260 && yPos <= 300) {
                printf("Print Clicked!\n");
                printImageWithDimensions(hwnd, L"resource/app_icon.ico", 600, 400);
                return 0;
            }

            // ☁️ زر Open File (فتح القائمة السحابية ومترجم الصور)
            if (xPos >= 300 && xPos <= 430 && yPos >= 400 && yPos <= 440) {
                printf("Open Cloud Menu Clicked!\n");
                OpenFileManager::Show(hInstance, hwnd);
                return 0;
            }

            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT clientRect;
            GetClientRect(hwnd, &clientRect);
            int width = clientRect.right - clientRect.left;
            int height = clientRect.bottom - clientRect.top;

            HDC memDC = CreateCompatibleDC(hdc);
            HBITMAP hbmMem = CreateCompatibleBitmap(hdc, width, height);
            HANDLE hOldBm = SelectObject(memDC, hbmMem);

            HBRUSH hbgBrush = CreateSolidBrush(RGB(255, 255, 255));
            FillRect(memDC, &clientRect, hbgBrush);
            DeleteObject(hbgBrush);

            drawGridBackground(memDC, clientRect, 30);
            drawGraphicalHeader(hwnd, memDC);
            heroSection(hwnd, memDC);
            drawActionButtons(hwnd, memDC);
            featureSection(hwnd, memDC);

            BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);

            SelectObject(memDC, hOldBm);
            DeleteObject(hbmMem);
            DeleteDC(memDC);

            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

inline void home(HINSTANCE hInstance = GetModuleHandle(NULL), DWORD style = WS_OVERLAPPEDWINDOW | WS_VISIBLE) {
    const wchar_t CLASS_NAME[] = L"HomeScreenClass";

    // 1. تحميل المقبض (HICON) أولاً
    HICON hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_MY_ICON));

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = HomeWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = NULL;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = hIcon;
    wc.hIconSm = hIcon;

    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Modular App - Home",
        style,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 720,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd) {
        // 2. 🎯 إجبار النافذة على ربط الأيقونة بـ HWND مباشرة عبر WM_SETICON
        SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
        SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);

        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
    }

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}
