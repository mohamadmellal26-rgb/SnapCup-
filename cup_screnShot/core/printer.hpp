#pragma once
#include <windows.h>
#include <gdiplus.h>

inline bool printImageWithDimensions(HWND hwnd, const wchar_t* imagePath, int printWidthPx, int printHeightPx) {
    PRINTDLGW pd = {};
    pd.lStructSize = sizeof(PRINTDLGW);
    pd.hwndOwner = hwnd;
    // ✅ تم تصحيح PD_NOPAGES إلى PD_NOPAGENUMS
    pd.Flags = PD_RETURNDC | PD_NOPAGENUMS | PD_NOSELECTION;

    if (!PrintDlgW(&pd)) {
        return false;
    }

    HDC hPrinterDC = pd.hDC;

    DOCINFOW di = {};
    di.cbSize = sizeof(DOCINFOW);
    di.lpszDocName = L"Printing Image Document";

    if (StartDocW(hPrinterDC, &di) > 0) {
        StartPage(hPrinterDC);

        Gdiplus::Graphics graphics(hPrinterDC);
        Gdiplus::Image image(imagePath);

        if (image.GetLastStatus() == Gdiplus::Ok) {
            graphics.DrawImage(&image, 100, 100, printWidthPx, printHeightPx);
        }

        EndPage(hPrinterDC);
        EndDoc(hPrinterDC);
    }

    DeleteDC(hPrinterDC);
    return true;
}
