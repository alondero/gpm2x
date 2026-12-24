/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee8a0.

#define WIN32_LEAN_AND_MEAN
#define WinGCreateBitmap WinGCreateBitmap_hidden
#define WinGCreateDC WinGCreateDC_hidden
#define WinGRecommendDIBFormat WinGRecommendDIBFormat_hidden
#include <windows.h>
#undef WinGCreateBitmap
#undef WinGCreateDC
#undef WinGRecommendDIBFormat

extern unsigned int old_bitmap;
int __stdcall WinGCreateBitmap(int, int, int);
int __stdcall WinGCreateDC(void);
int __stdcall WinGRecommendDIBFormat(int);

HDC create_movie_dc(unsigned int width, int height)
{
    unsigned char this_bitmap_info[0x428];
    HGDIOBJ j;
    unsigned char picture_bits[4];
    HDC dc_m;

    if (WinGRecommendDIBFormat(this_bitmap_info) == 0) {
        return (HDC)0x0;
    }
    *(int *)(this_bitmap_info + 8) = -height;
    *(unsigned int *)(this_bitmap_info + 4) = width;
    dc_m = (HDC)WinGCreateDC();
    if (dc_m != (HDC)0x0) {
        j = (HGDIOBJ)WinGCreateBitmap(dc_m, this_bitmap_info, picture_bits);
        if (j != (HGDIOBJ)0x0) {
            old_bitmap = SelectObject(dc_m, j);
        }
        else {
            DeleteDC(dc_m);
            dc_m = (HDC)0x0;
        }
    }
    return dc_m;
}
