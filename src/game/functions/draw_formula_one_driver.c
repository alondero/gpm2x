/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042a4c0.

#include "control.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int marked_driver_row;
extern char text_colour;
extern int draw_text();
extern int driver_name_from_byte();
extern int shade_area();
extern int show_area();
extern int memcpy();

void draw_formula_one_driver(int control, int redraw)
{
    struct driver *the_record;
    int the_driver;
    int x;

    if (redraw != 0) {
        shade_area((control - 2) % 4 * 0x96 + 0x2d, (control - 2) / 4 * 0x11 + 0x46, 0x6c, 0x10, 0x700);
    }
    the_driver = panel_controls[control].value;
    the_record = &drivers[the_driver];
    if (marked_driver_row == control) {
        text_colour = 0xdc;
        memcpy(&drivers[78], the_record, 0xae);
    }
    else {
        text_colour = 0xb;
    }
    x = draw_text(driver_name_from_byte(the_record->id), (control - 2) % 4 * 0x96 + 0x2d, (control - 2) / 4 * 0x11 + 0x46, 0);
    if (the_record->pays_to_drive != 0) {
        draw_text("  *", x, (control - 2) / 4 * 0x11 + 0x46, 0);
    }
    if (redraw != 0) {
        show_area((control - 2) % 4 * 0x96 + 0x2d, (control - 2) / 4 * 0x11 + 0x46, 0x90, 0x10);
    }
}
