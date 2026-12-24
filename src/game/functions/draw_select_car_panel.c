/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052b6b0.

#include "car.h"
#include "team.h"

extern int page_choice_2;
extern int panel_y;
extern int panel_x;
extern int panel_width;
void draw_box();
int driver_name();
void draw_panel_text();

void draw_select_car_panel(void)
{
    int this_color;
    int count_8;
    int yy;
    int b;
    int car;

    count_8 = 0;
    draw_box(panel_x + 0x12, panel_y + 0x22, panel_width - 0x24, 0xeb, 1);
    for (b = 0; b < 0x1a; b++) {
        car = teams[b >> 1].race_driver[b & 1];
        if (car >= 0) {
            if ((page_choice_2 - 2) == count_8) {
                this_color = 100;
            } else {
                this_color = 11;
            }
            if (count_8 >= 0xd) {
                yy = (count_8 - 0xd) * 16;
            } else {
                yy = count_8 * 16;
            }
            draw_panel_text(driver_name(cars[car].driver),
                (count_8 < 0xd ? 0x23 : 0xf0) - 0xa,
                yy + 0x24,
                0,
                this_color);
            count_8++;
        }
    }
}
