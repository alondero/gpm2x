/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004127b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "colour.h"

extern unsigned int framebuffer;
extern unsigned int palette;
extern unsigned int window_dc;
extern unsigned int main_window;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int set_system_colours(struct colour *colours, int count);

void fade_in_colours(struct colour *colours)
{
    HDC dc_8;
    int b;
    unsigned int screen_8;
    struct colour the_colours[256];
    unsigned int c;

    screen_8 = framebuffer;
    for (c = 0; c < 0x100; c = c + 1) {
        the_colours[c].red = 0;
        the_colours[c].green = 0;
        the_colours[c].blue = 0;
        the_colours[c].reserved = 0;
    }
    dc_8 = GetDC(main_window);
    for (c = 0; c < 0x3c; c = c + 1) {
        if (palette != (HGDIOBJ)0x0) {
            DeleteObject(palette);
        }
        palette = (HGDIOBJ)set_system_colours(the_colours, 0x100);
        use_palette(window_dc, palette, 0);
        for (b = 0; b < 0x100; b = b + 1) {
            the_colours[b].red = the_colours[b].red + 5;
            if (colours[b].red < the_colours[b].red) {
                the_colours[b].red = colours[b].red;
            }
            the_colours[b].blue = the_colours[b].blue + 5;
            if (colours[b].blue < the_colours[b].blue) {
                the_colours[b].blue = colours[b].blue;
            }
            the_colours[b].green = the_colours[b].green + 5;
            if (colours[b].green < the_colours[b].green) {
                the_colours[b].green = colours[b].green;
            }
            the_colours[b].reserved = 0;
        }
    }
    ReleaseDC(main_window, dc_8);
    refresh_area(0, 0, 0x280, 0x1cc);
}
