/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00448020.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned char small_pictures;
extern char time_control_minutes;
extern char time_limit_minutes;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);

void draw_time_control_panel(void)
{
    int counter_2;
    int the_values[6] = {0, 0, 0, 0, 0, 0};

    counter_2 = 0;
    if (time_control_minutes == 0) {
        the_values[1] = 1;
    }
    else {
        the_values[0] = 1;
    }
    for (; counter_2 < 2; counter_2 = counter_2 + 1) {
        if (the_values[counter_2] == 1) {
            draw_picture(1, panel_x + 0x11, counter_2 * 0x19 + 0x46 + panel_y, 0x14, 0x14,
                &small_pictures);
        }
        else {
            draw_picture(0, panel_x + 0x11, counter_2 * 0x19 + 0x46 + panel_y, 0x14, 0x14,
                &small_pictures);
            if (counter_2 < 1) {
                draw_panel_text("----", 0x8c, counter_2 * 0x19 + 0x46, 0, 0xb);
            }
        }
        draw_panel_text(load_text(counter_2 + 0x853), 0x2d, counter_2 * 0x19 + 0x46, 0, 0xb);
    }
    if (time_limit_minutes == 0) {
        the_values[4] = 1;
    }
    else {
        the_values[3] = 1;
    }
    for (counter_2 = 0; counter_2 < 2; counter_2 = counter_2 + 1) {
        if (the_values[counter_2 + 3] == 1) {
            draw_picture(1, panel_x + 0xe6, counter_2 * 0x19 + 0x46 + panel_y, 0x14, 0x14,
                &small_pictures);
        }
        else {
            draw_picture(0, panel_x + 0xe6, counter_2 * 0x19 + 0x46 + panel_y, 0x14, 0x14,
                &small_pictures);
            if (counter_2 < 1) {
                draw_panel_text("----", 0x163, counter_2 * 0x19 + 0x46, 0, 0xb);
            }
        }
        draw_panel_text(load_text(counter_2 + 0x856), 0xff, counter_2 * 0x19 + 0x46, 0, 0xb);
    }
    draw_panel_text(load_text(0x127b), 0x32, 0x23, 0, 100);
    draw_panel_text(load_text(0x127c), 0x10e, 0x23, 0, 100);
}
