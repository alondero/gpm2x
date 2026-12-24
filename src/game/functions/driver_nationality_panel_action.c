/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043ffc0.

#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned int chosen_nationality;
extern unsigned int panel_control;
int close_panel(unsigned char flags);
int show_customise_driver_panel(void);
int draw_nationality(unsigned int picture, int redraw);

void driver_nationality_panel_action(void)
{
    unsigned int old;

    switch (panel_control) {
    case 0:
        drivers[page_choice_2].country = chosen_nationality;
    case 1:
        close_panel(4);
        show_customise_driver_panel();
        break;
    default:
        old = chosen_nationality;
        chosen_nationality = panel_control - 2;
        draw_nationality(old, 1);
        draw_nationality(chosen_nationality, 1);
        break;
    }
}
