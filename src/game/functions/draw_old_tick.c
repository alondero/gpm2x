/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040f750.

extern char small_pictures[];
extern unsigned char toolbar_old_style_choice;
extern int draw_picture();
extern int show_area();
extern int restore_area();

void draw_old_tick(void)
{
    int x;

    return;
    x = 0x1e;
    restore_area(x, 0x172, 0x14, 0x14);
    draw_picture(toolbar_old_style_choice == 0 ? 0 : 1, x, 0x172, 0x14, 0x14, (int)small_pictures);
    show_area(x, 0x172, 0x14, 0x14);
}
