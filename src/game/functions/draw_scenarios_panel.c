/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004469f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int unused_0;
extern int unused_1;
extern unsigned int page_choice_1;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_title(int as_heading);
int draw_wide_button(int x, int y, int tiles, int pressed, int first_text, int text_number, int redraw);
int draw_scenario_text(int redraw);

void draw_scenarios_panel(void)
{

    int i;

    i = 0;
    draw_panel_title(0);
    for (; i < 5; i = i + 1) {
        draw_wide_button(panel_x + 0x14, i * 0x23 + panel_y + 0x37, 3, page_choice_1 == i,
            1, i, 0);
    }
    draw_scenario_text(0);
    draw_text(load_text(0x1267), panel_x + 0x14, panel_y + 0x14, 0);
}
