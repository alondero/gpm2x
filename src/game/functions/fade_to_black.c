/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a2100.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGSetDIBColorTable

typedef int code();

extern unsigned int window_dc;
extern unsigned int framebuffer;
extern unsigned char ui_mode;
extern unsigned int memory_dc;
extern unsigned int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int clear_screen(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int set_system_colours(int colours, int count);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

void fade_to_black(code *callback_2)
{
    unsigned int the_saved_mode;
    unsigned int outer;
    int inner_3;
    PALETTEENTRY *cursor;
    code *the_callback;
    PALETTEENTRY source[256];
    PALETTEENTRY the_dest[256];

    the_saved_mode = framebuffer;
    cursor = the_dest;
    the_callback = callback_2;
    GetPaletteEntries(palette, 0, 0x100, source);
    for (outer = 0; outer < 0x100; outer = outer + 1) {
        the_dest[outer].peBlue = source[outer].peRed;
        the_dest[outer].peGreen = source[outer].peGreen;
        the_dest[outer].peRed = source[outer].peBlue;
        the_dest[outer].peFlags = 0;
    }
    for (outer = 0; outer < 0x16; outer = outer + 1) {
        cursor = the_dest;
        for (inner_3 = 0; inner_3 < 0x100; inner_3 = inner_3 + 1) {
            if (0xc < cursor->peBlue) {
                cursor->peBlue = cursor->peBlue - 0xc;
            }
            else {
                cursor->peBlue = 0;
            }
            if (0xc < cursor->peRed) {
                cursor->peRed = cursor->peRed - 0xc;
            }
            else {
                cursor->peRed = 0;
            }
            if (0xc < cursor->peGreen) {
                cursor->peGreen = cursor->peGreen - 0xc;
            }
            else {
                cursor->peGreen = 0;
            }
            cursor->peFlags = 0;
            cursor = cursor + 1;
        }
        palette = (HPALETTE)set_system_colours((int)the_dest, 0x100);
        use_palette(window_dc, palette, 0);
        WinGSetDIBColorTable(memory_dc, 0, 0x100, (int)the_dest);
    }
    clear_screen(10);
    refresh_area(0, 0, 0x280, 0x1cc);
    ui_mode = 0xb;
    (*the_callback)();
}
