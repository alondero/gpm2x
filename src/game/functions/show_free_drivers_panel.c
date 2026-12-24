/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042aa90.

#include "text.h"
#include "driver.h"

extern char draw_formula_one_drivers_panel[];
extern char formula_one_drivers_panel_action[];
extern int marked_driver_row;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int open_panel();
extern int add_panel_control();
extern int add_panel_area();
extern int show_panel();
extern int close_panel();
extern int show_pick_driver_to_hire_panel();
extern int driver_is_known();
extern int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_free_drivers_panel(void)
{
    int count_7;
    int unread_8;
    int driver_2;

    open_panel(load_text(0x1914), 0, 0, 1, (int)draw_formula_one_drivers_panel, (int)formula_one_drivers_panel_action);
    add_panel_control(0, load_text(0x12f0), 0, 0, 2, 0x6f, 1, 0, 0x4100);
    add_panel_control(0, load_text(0x1ef1), 0, 0, 2, 0x66, 2, 0, 0x5000);
    count_7 = 0;
    marked_driver_row = 2;
    for (driver_2 = 0; driver_2 < 0x4e; driver_2++) {
        unread_8 = (int)(&drivers[driver_2]);
        if (driver_is_known(driver_2) != 0 && drivers[driver_2].team >= 0xd) {
            add_panel_area(driver_2, count_7 % 4 * 0x96 + 0x2d, count_7 / 4 * 0x11 + 0x46, count_7 % 4 * 0x96 + 0xb9, count_7 / 4 * 0x11 + 0x56);
            count_7++;
        }
    }
    if (count_7 == 0) {
        show_message(main_window, load_text(0x273a), load_title(0x2201), 0);
        close_panel(4);
        show_pick_driver_to_hire_panel();
    }
    else {
        show_panel(0);
    }
}
