/* Replaces src/game/functions/save_or_restore_area.c.
 *
 * Changed: saves and restores retained HD HUD state alongside saved_area_dc, and the marks of the paint layer with
 * the pixels of the area (src/port/livery.c).
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../hud_bridge.h"
#include "../../platform/paint.h"

extern int framebuffer;
extern unsigned int saved_area_old_bitmap;
extern unsigned int saved_area_bitmap;
extern unsigned int saved_area_dc;
extern int memory_dc;
extern unsigned char saved_area_count;

void save_or_restore_area(int x, int y, int width, int height, unsigned char flags)
{
    void *hwnd = hud_current_window_handle();

    if (((flags & 2) == 2) || (saved_area_count > 1)) {
        saved_area_count = 0;
        BitBlt(memory_dc, x, y, width, height, saved_area_dc, 0, 0, 0xcc0020);
        saved_area_old_bitmap = SelectObject(saved_area_dc, saved_area_bitmap);
        DeleteObject(saved_area_old_bitmap);
        DeleteDC(saved_area_dc);
        paint_restore_area((unsigned char *)framebuffer, x, y, width, height);
        hud_restore_saved_area(hwnd);
    }
    if ((flags & 1) == 1) {
        saved_area_count++;
        saved_area_dc = CreateCompatibleDC(memory_dc);
        saved_area_old_bitmap = CreateCompatibleBitmap(memory_dc, width, height);
        saved_area_bitmap = SelectObject(saved_area_dc, saved_area_old_bitmap);
        BitBlt(saved_area_dc, 0, 0, width, height, memory_dc, x, y, 0xcc0020);
        paint_save_area((unsigned char *)framebuffer, x, y, width, height);
        hud_save_area(hwnd, x, y, width, height);
    }
    if (((flags & 2) == 2) || ((flags & 4) == 4)) {
        saved_area_old_bitmap = SelectObject(saved_area_dc, saved_area_bitmap);
        DeleteObject(saved_area_old_bitmap);
        DeleteDC(saved_area_dc);
        if ((flags & 4) == 4 && (flags & 2) == 0) {
            paint_discard_area((unsigned char *)framebuffer);
            hud_discard_saved_area(hwnd);
        }
    }
}
