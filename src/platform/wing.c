/* WinG, the drawing library of Windows 3.1, on top of what every Windows since then has. Only the functions the game calls. */
#include <windows.h>

#include "hud.h"
#include "image.h"
#include "view.h"

HDC WINAPI WinGCreateDC(void)
{
    return CreateCompatibleDC(NULL);
}

BOOL WINAPI WinGRecommendDIBFormat(BITMAPINFO *format)
{
    if (!format) {
        return FALSE;
    }
    format->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    format->bmiHeader.biWidth = 320;
    format->bmiHeader.biHeight = 1;
    format->bmiHeader.biPlanes = 1;
    format->bmiHeader.biBitCount = 8;
    format->bmiHeader.biCompression = BI_RGB;
    format->bmiHeader.biSizeImage = 0;
    format->bmiHeader.biXPelsPerMeter = 0;
    format->bmiHeader.biYPelsPerMeter = 0;
    format->bmiHeader.biClrUsed = 0;
    format->bmiHeader.biClrImportant = 0;
    return TRUE;
}

HBITMAP WINAPI WinGCreateBitmap(HDC dc, BITMAPINFO *format, void **bits)
{
    void *surface = NULL;
    HBITMAP bitmap = CreateDIBSection(dc, format, DIB_RGB_COLORS, &surface, NULL, 0);
    if (bits) {
        *bits = bitmap ? surface : NULL;
    }
    return bitmap;
}

void * WINAPI WinGGetDIBPointer(HBITMAP bitmap, BITMAPINFO *format)
{
    DIBSECTION section;
    if (GetObjectW(bitmap, sizeof(section), &section) != sizeof(section)) {
        return NULL;
    }
    if (format) {
        format->bmiHeader = section.dsBmih;
    }
    return section.dsBm.bmBits;
}

UINT WINAPI WinGSetDIBColorTable(HDC dc, UINT start, UINT entries, RGBQUAD *colors)
{
    if (start == 0 && entries == 256 && colors != NULL) {
        unsigned char rgb[768];
        UINT i;
        for (i = 0; i < 256; i++) {
            rgb[i * 3] = colors[i].rgbRed;
            rgb[i * 3 + 1] = colors[i].rgbGreen;
            rgb[i * 3 + 2] = colors[i].rgbBlue;
        }
        image_set_palette(rgb);
    }
    hud_set_palette(start, entries, colors);
    return SetDIBColorTable(dc, start, entries, colors);
}

/* The size of the window on the screen is the business of view.c. */
BOOL WINAPI WinGStretchBlt(HDC destination, INT x_destination, INT y_destination, INT width_destination, INT height_destination, HDC source, INT x_source, INT y_source, INT width_source, INT height_source)
{
    return view_blit(destination, x_destination, y_destination, width_destination, height_destination, source, x_source, y_source, width_source, height_source);
}

BOOL WINAPI WinGBitBlt(HDC destination, INT x_destination, INT y_destination, INT width, INT height, HDC source, INT x_source, INT y_source)
{
    return view_blit(destination, x_destination, y_destination, width, height, source, x_source, y_source, width, height);
}
