/* The platform layer without the game: the packet check and drawing through WinG. */
#include <stdio.h>
#include <string.h>
#include <windows.h>

int __fastcall block_checksum(int count, int start, const unsigned char *data);
HDC WINAPI WinGCreateDC(void);
BOOL WINAPI WinGRecommendDIBFormat(BITMAPINFO *info);
HBITMAP WINAPI WinGCreateBitmap(HDC dc, const BITMAPINFO *info, void **bits);
void *WINAPI WinGGetDIBPointer(HBITMAP bitmap, BITMAPINFO *info);
UINT WINAPI WinGSetDIBColorTable(HDC dc, UINT start, UINT count, const RGBQUAD *colours);

void __cdecl qsort(void *start, size_t count, size_t width, int(__cdecl *compare)(const void *, const void *));
int WINAPI screen_GetDeviceCaps(HDC dc, int question);
UINT WINAPI screen_GetSystemPaletteEntries(HDC dc, UINT start, UINT count, PALETTEENTRY *entries);

static int failures;

static void check(int passed, const char *what)
{
    printf("%s: %s\n", passed ? "ok" : "FAILED", what);
    failures += !passed;
}

static int __cdecl by_remainder(const void *a, const void *b)
{
    return *(const int *)a % 3 - *(const int *)b % 3;
}

static void check_sort(void)
{
    /* What the qsort in LIBC.LIB of Visual C++ 2.0 makes of the numbers 0 to 19. */
    static const int expected[20] = {15, 0, 18, 3, 12, 6, 9, 7, 1, 4, 10, 16, 13, 19, 11, 14, 17, 2, 8, 5};
    int numbers[20], i;

    for (i = 0; i < 20; i++) {
        numbers[i] = i;
    }
    qsort(numbers, 20, sizeof(numbers[0]), by_remainder);
    check(memcmp(numbers, expected, sizeof(expected)) == 0, "equal entries are sorted into the order of 1994");
}

static void check_colours(void)
{
    PALETTEENTRY colours[256];

    check(screen_GetDeviceCaps(NULL, NUMCOLORS) == 20, "20 colours belong to Windows");
    check(screen_GetSystemPaletteEntries(NULL, 0, 256, colours) == 256 && colours[0].peRed == 0
              && colours[249].peRed == 0xFF && colours[249].peGreen == 0 && colours[255].peBlue == 0xFF,
          "they are black, red and white where the game expects them");
}

int main(void)
{
    struct { BITMAPINFOHEADER header; RGBQUAD colours[256]; } info = {0};
    RGBQUAD colour = {30, 20, 10, 0};
    unsigned char *bits = NULL;
    HBITMAP bitmap;
    HDC dc;

    check_sort();
    check_colours();
    check(block_checksum(9, 0, (const unsigned char *)"123456789") == 0x31C3, "the packet check is the one of XMODEM");
    check(block_checksum(0, 0x1234, NULL) == 0x1234, "no data leaves the packet check alone");

    check(WinGRecommendDIBFormat((BITMAPINFO *)&info) && info.header.biBitCount == 8, "pictures have 256 colours");
    info.header.biWidth = 640;
    info.header.biHeight = -480;
    dc = WinGCreateDC();
    bitmap = WinGCreateBitmap(dc, (BITMAPINFO *)&info, (void **)&bits);
    check(bitmap != NULL && bits != NULL, "a picture has memory that the game can draw into");
    if (bitmap == NULL || bits == NULL) {
        return 1;
    }
    check(WinGGetDIBPointer(bitmap, NULL) == bits, "that memory is found again from the picture");
    SelectObject(dc, bitmap);
    check(WinGSetDIBColorTable(dc, 7, 1, &colour) == 1, "a colour can be changed");
    bits[640 * 2 + 5] = 7;
    GdiFlush();
    check(GetPixel(dc, 5, 2) == RGB(10, 20, 30), "a byte in memory is a pixel of that colour, counted from the top");
    return failures != 0;
}
