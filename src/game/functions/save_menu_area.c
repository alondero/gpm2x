/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040ada0.

extern unsigned short menu_area_left;
extern unsigned short menu_area_top;
extern unsigned short menu_area_right;
extern unsigned short menu_area_bottom;
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);

void save_menu_area(int x, int y, int right, int bottom)
{
    save_or_restore_area(x, y, right - x, bottom - y, 1);
    menu_area_left = (short)x;
    menu_area_right = (short)right;
    menu_area_top = (short)y;
    menu_area_bottom = (short)bottom;
}
