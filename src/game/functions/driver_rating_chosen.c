/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00440140.

#include "control.h"
#include "driver.h"

extern unsigned char kept_drop_down_control;
extern unsigned int page_choice_2;
extern unsigned char ui_mode;
int show_customise_driver_panel(void);
int draw_drop_down_button(int control, int line);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int memcpy();

void driver_rating_chosen(char line, unsigned char row)
{
    if (line != -1) {
        if (row < 0xe) {
            (&drivers[page_choice_2].character)[(unsigned int)row - 2] = line;
        }
        else if (row == 0xe) {
            drivers[page_choice_2].country = line;
        }
        memcpy(&panel_controls[0], &kept_drop_down_control, 0x40);
        ui_mode = 10;
        draw_drop_down_button(0, (int)line);
        show_area(panel_controls[0].left, panel_controls[0].top, 0xa0, 0x20);
        ui_mode = 0xb;
    }
    show_customise_driver_panel();
}
