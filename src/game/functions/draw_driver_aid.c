/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00459650.

#include "rules.h"
#include "chassis.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern unsigned char tick_cross_pictures;
extern int graphics_buffer;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void draw_driver_aid(unsigned int line, int redraw)
{
    int places [18];

    places[9] = 0x87;
    places[10] = 300;
    places[0xb] = 0x1d1;
    places[0xc] = 0x87;
    places[0xd] = 300;
    places[0xe] = 0x1d1;
    places[0xf] = 0x87;
    places[0x10] = 300;
    places[0x11] = 0x1d1;
    places[0] = 0x78;
    places[1] = 0x78;
    places[2] = 0x78;
    places[3] = 0xd7;
    places[4] = 0xd7;
    places[5] = 0xd7;
    places[6] = 0x136;
    places[7] = 0x136;
    places[8] = 0x136;
    restore_area(places[line + 9] - 0x29, places[line] + 2, 0x28, 0x28);
    if (teams[page_choice_1].line_progress[line] != 0) {
        if ((teams[page_choice_1].line_progress[line] != 0) &&
            ((1 << line &
            (unsigned int)chassis[page_choice_1][page_choice_2].driver_aids) != 0)) {
            draw_picture(1, places[line + 9] - 0x29, places[line] + 2, 0x28, 0x24, &tick_cross_pictures);
        }
        else {
            draw_picture(0, places[line + 9] - 0x29, places[line] + 2, 0x28, 0x24, &tick_cross_pictures);
        }
    }
    if (rules.banned_driver_aids & 1 << line) {
        draw_picture(3, places[line + 9] + 0x41, places[line] + 2, 0x28, 0x2c, graphics_buffer + 15000
            );
    }
    else {
        restore_area(places[line + 9] + 0x41, places[line] + 2, 0x26, 0x28);
    }
    if (redraw != 0) {
        show_area(places[line + 9] - 0x28, places[line] + 2, 0xbe, 0x46);
    }
}
