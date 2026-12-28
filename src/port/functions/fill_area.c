/* Replaces src/game/functions/fill_area.c.
 *
 * Changed: prunes retained HD HUD primitives inside the overwritten rectangle, tells the HD compositor
 * that the fill lies on top of a box or panel recorded before, and takes the marks of the paint
 * layer off the pixels it fills through Windows (src/port/livery.c).
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../hud_bridge.h"
#include "../../platform/paint.h"

extern unsigned int memory_dc;
extern unsigned int framebuffer;
extern unsigned int palette;

void fill_area(int x, int y, int width, int height, int colour)
{
    PALETTEENTRY colours[256];
    HBRUSH brush;
    RECT this_rect;

    hud_clear_rect(hud_current_window_handle(), x, y, width, height);
    hud_drawn_on_page(hud_current_window_handle(), x, y, width, height, 0, 0, 1);
    GetPaletteEntries(palette, 0, 0x100, colours);
    brush = CreateSolidBrush(RGB(colours[colour].peRed, colours[colour].peGreen, colours[colour].peBlue));
    this_rect.left = x;
    this_rect.top = y;
    this_rect.right = width + x;
    this_rect.bottom = height + y;
    FillRect(memory_dc, &this_rect, brush);
    DeleteObject(brush);
    paint_clear((unsigned char *)framebuffer, x, y, width, height);
}
