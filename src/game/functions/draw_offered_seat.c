/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00417370.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "driver.h"

extern int page_choice_1;
extern int page_choice_3;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_offered_seat(int flags)
{
    int the_left;
    int this_top[1] = {0x2b};

    the_left = 0x153;
    if (drivers[page_choice_1].team == player_team) {
        the_left = 0x24;
    }
    text_colour = 0xb;
    if (page_choice_3 == 0) {
        draw_text(load_text(0x13e), this_top[0] + the_left, 100, 0);
    }
    else if (page_choice_3 == 1) {
        draw_text(load_text(0x13f), this_top[0] + the_left, 100, 0);
    }
    else {
        draw_text(load_text(0x136), this_top[0] + the_left, 100, 0);
    }
    if ((flags & 4) == 0) {
        refresh_area(the_left + 0x2b, 100, 10, 0x75);
    }
}
