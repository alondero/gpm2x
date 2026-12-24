/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043da90.

#include "text.h"
#include "team.h"

extern int page_choice_1;
extern int panel_y;
extern char text_buffer[];
extern int panel_x;
extern int graphics_buffer;
extern int app_instance;
extern int draw_panel_text();
extern int draw_picture();
extern int draw_panel_title();
extern int draw_outline();
extern int frame_controls();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_team_logo_panel(void)
{
    int logos_left;
    int this_logo;
    int h;
    int the_picture;
    int i;
    int top;

    h = 0;
    i = 0;
    the_picture = -1;
    logos_left = panel_x + 0x19;
    top = panel_y + 0x37;
    draw_panel_title(0);
    frame_controls(2, 6, 1);
    draw_panel_text(load_text(0x118b), 0x14, 0x23, 0, 0xdc);
    for (; i < 5; i++) {
        for (h = 0; h < 8; h++) {
            the_picture++;
            draw_picture(the_picture, h * 0x26 + logos_left, i * 0x26 + top, 0x20, 0x20, graphics_buffer);
        }
    }
    this_logo = teams[page_choice_1].logo;
    h = this_logo % 8 * 0x26 + logos_left;
    i = this_logo / 8 * 0x26 + top;
    draw_outline(h - 2, i - 2, 0x24, 0x24, 0xb);
}
