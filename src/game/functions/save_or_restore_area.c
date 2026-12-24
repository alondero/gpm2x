/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004082b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int saved_area_old_bitmap;
extern unsigned int saved_area_bitmap;
extern unsigned int saved_area_dc;
extern int memory_dc;
extern unsigned char saved_area_count;

void save_or_restore_area(int x, int y, int width, int height, unsigned char flags)
{
    if (((flags & 2) == 2) || (saved_area_count > 1)) {
        saved_area_count = 0;
        BitBlt(memory_dc, x, y, width, height, saved_area_dc, 0, 0, 0xcc0020);
        saved_area_old_bitmap = SelectObject(saved_area_dc, saved_area_bitmap);
        DeleteObject(saved_area_old_bitmap);
        DeleteDC(saved_area_dc);
    }
    if ((flags & 1) == 1) {
        saved_area_count++;
        saved_area_dc = CreateCompatibleDC(memory_dc);
        saved_area_old_bitmap = CreateCompatibleBitmap(memory_dc, width, height);
        saved_area_bitmap = SelectObject(saved_area_dc, saved_area_old_bitmap);
        BitBlt(saved_area_dc, 0, 0, width, height, memory_dc, x, y, 0xcc0020);
    }
    if (((flags & 2) == 2) || ((flags & 4) == 4)) {
        saved_area_old_bitmap = SelectObject(saved_area_dc, saved_area_bitmap);
        DeleteObject(saved_area_old_bitmap);
        DeleteDC(saved_area_dc);
    }
}
