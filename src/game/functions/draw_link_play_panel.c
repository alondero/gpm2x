/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044b5f0.

#include "control.h"

extern int link_service_count;
extern int page_choice_1;
extern int panel_y;
int draw_page_background(char background);
int draw_panel_title(int as_heading);
int draw_link_service_button(int x, int y, int tiles, int pressed, unsigned int unused_text, int service, int redraw);

void draw_link_play_panel(void)
{
    int i;

    i = 0;
    draw_page_background(99);
    draw_panel_title(0);
    for (; i < link_service_count; i = i + 1) {
        draw_link_service_button(panel_controls[i + 5].left, i * 0x1e + panel_y + 0x20, 5,
            page_choice_1 == i, 0x3a9a, i, 0);
    }
}
