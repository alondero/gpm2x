/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee970.

#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGGetDIBPointer
#undef WinGSetDIBColorTable

extern unsigned int movie_dc;
extern unsigned int movie_pixels;
extern unsigned int movie_bitmap;
extern unsigned int old_bitmap;
HDC create_movie_dc(unsigned int width, int height);
int __stdcall WinGGetDIBPointer(int, int);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

unsigned int create_movie_picture(unsigned int colours)
{
    unsigned char bitmap_info [1064];

    movie_dc = (HDC)create_movie_dc(0x140, 200);
    if (movie_dc != (HDC)0x0) {
        movie_bitmap = SelectObject(movie_dc, old_bitmap);
        if (movie_bitmap != (HGDIOBJ)0x0) {
            if (SelectObject(movie_dc, movie_bitmap) != (HGDIOBJ)0x0) {
                movie_pixels = WinGGetDIBPointer(movie_bitmap, bitmap_info);
                if (movie_pixels != 0) {
                    WinGSetDIBColorTable(movie_dc, 0, 0x100, colours);
                    return 1;
                }
            }
        }
    }
    return 0;
}
