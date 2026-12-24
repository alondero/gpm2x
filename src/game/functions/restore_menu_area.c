/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040adf0.

extern short menu_area_left;
extern short menu_area_top;
extern short menu_area_right;
extern short menu_area_bottom;
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);

void restore_menu_area(void)
{
    if (menu_area_left >= 0) {
        save_or_restore_area((int)menu_area_left, (int)menu_area_top, (int)menu_area_right - (int)menu_area_left,
            (int)menu_area_bottom - (int)menu_area_top, 2);
    }
}
