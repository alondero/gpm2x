/* Replaces src/game/functions/fill_with_pattern.c.
 *
 * Changed: takes the marks of the paint layer off the pixels it fills, which it writes through Windows and not
 * through the framebuffer (src/port/livery.c).
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../platform/paint.h"

extern unsigned int memory_dc;
extern unsigned int framebuffer;
extern unsigned int palette;

void fill_with_pattern(int x, int y, int width, int height, int front_colour, int back_colour)
{
    RECT this_rect;
    HBRUSH brush;
    HBITMAP bitmap;
    PALETTEENTRY the_colours [256];
    BITMAP description;
    unsigned int colour;
    unsigned int pattern[8] = {0xff, 0xf7, 0xff, 0xdd, 0xff, 0x7f, 0xff, 0xff};

    GetPaletteEntries(palette, 0, 0x100, the_colours);
    colour = RGB(the_colours[back_colour].peRed, the_colours[back_colour].peGreen, the_colours[back_colour].peBlue);
    SetTextColor(memory_dc, colour);
    this_rect.left = x;
    this_rect.top = y;
    this_rect.right = width + x;
    this_rect.bottom = height + y;
    colour = RGB(the_colours[front_colour].peRed, the_colours[front_colour].peGreen, the_colours[front_colour].peBlue);
    SetBkColor(memory_dc, colour);
    SetBkMode(memory_dc, 2);
    description.bmType = 0;
    description.bmWidth = 8;
    description.bmHeight = 8;
    description.bmWidthBytes = 2;
    description.bmPlanes = 1;
    description.bmBitsPixel = 1;
    description.bmBits = &pattern[0];
    bitmap = CreateBitmapIndirect(&description);
    brush = CreatePatternBrush(bitmap);
    FillRect(memory_dc, &this_rect, brush);
    DeleteObject(brush);
    DeleteObject(bitmap);
    paint_clear((unsigned char *)framebuffer, x, y, width, height);
}
