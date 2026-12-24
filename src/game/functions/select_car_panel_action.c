/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052b7e0.

#include "control.h"
#include "car.h"

extern int page_choice_2;
extern int panel_y;
extern int panel_x;
extern int panel_control;
extern int draw_panel_text();
extern int close_panel();
extern int driver_name();
extern int show_area();
extern int show_lap_times_of();

void select_car_panel_action(void)
{
    int row;

    switch (panel_control) {
    case 0:
        close_panel(4);
        show_lap_times_of(panel_controls[page_choice_2].value);
        return;
    case 1:
        close_panel(0);
        return;
    default:
        if (panel_control != page_choice_2) {
            row = page_choice_2 - 2;
            if (row >= 0) {
                draw_panel_text(driver_name(cars[panel_controls[page_choice_2].value].driver), (row < 0xd ? 0x23 : 0xf0) - 0xa, (row >= 0xd ? row - 0xd << 4 : row << 4) + 0x24, 0, 0xb);
                show_area((row < 0xd ? 0x23 : 0xf0) + panel_x - 0xa, (int)((unsigned int)(row >= 0xd ? row - 0xd << 4 : row << 4) + 0x24) + panel_y, 0x96, 0x10);
            }
            page_choice_2 = panel_control;
            row = page_choice_2 - 2;
            draw_panel_text(driver_name(cars[panel_controls[page_choice_2].value].driver), (row < 0xd ? 0x23 : 0xf0) - 0xa, (row >= 0xd ? row - 0xd << 4 : row << 4) + 0x24, 0, 0x64);
            show_area((row < 0xd ? 0x23 : 0xf0) + panel_x - 0xa, (int)((unsigned int)(row >= 0xd ? row - 0xd << 4 : row << 4) + 0x24) + panel_y, 0x96, 0x10);
        }
        return;
    }
}
