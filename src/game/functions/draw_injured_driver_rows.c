/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041ac80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "driver.h"
#include "team.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char team_names;
extern unsigned int sponsor_order[];
extern unsigned char text_buffer[];
extern unsigned int app_instance;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text();
unsigned char * driver_name();
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void draw_injured_driver_rows(int clear_first, int redraw)
{
    int this_end;
    int this_row;
    int f;
    int g;

    this_row = page_choice_1;
    g = 0x55;
    this_end = page_choice_2;
    f = 0x154;
    if (clear_first != 0) {
        restore_area(0x1e, 100, 0x176, 0xcd);
    }
    if (this_row + 10 < this_end) {
        this_end = this_row + 10;
    }
    for (; this_row < this_end; this_row = this_row + 1) {
        g = g + 0x14;
        draw_panel_text(driver_name(sponsor_order[this_row]), 0x23, g, 0, 0xb);
        draw_panel_text(&team_names +
            (unsigned int)teams[(unsigned int)drivers[sponsor_order[this_row]].team].name
            * 0x14, 0x9b, g, 0, 0xb);
        if (drivers[sponsor_order[this_row]].absence_cause == 0) {
            draw_panel_text(load_text(0x23b3), 0xfa, g, 0, 0xb);
        }
        else {
            draw_panel_text(load_text(0x235e), 0xfa, g, 0, 0xb);
        }
        if (drivers[sponsor_order[this_row]].absence_cause == 'd') {
            draw_text(load_text(0xc85), f, g, 0);
        }
        else {
            draw_number((int)drivers[sponsor_order[this_row]].absence_races, f, g, 0);
        }
    }
    if (redraw != 0) {
        show_area(0x1e, 100, 0x176, 0xcd);
    }
}
