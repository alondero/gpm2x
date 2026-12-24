/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004442c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int page_button_pictures;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned char * country_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_half_size_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_panel_title(int as_heading);
int draw_box(int x, int y, int width, int height, int style);

void draw_customise_teams_panel(void)
{
    int this_loop;
    int f;

    draw_panel_title(0);
    for (this_loop = 0; this_loop < 0xd; this_loop = this_loop + 1) {
        f = this_loop * 0x12 + 0x57;
        draw_box(0x20c, f - 1, 0x11, 0x11, 1);
        draw_box(0x1da, f - 1, 0x11, 0x11, 1);
        draw_box(0x23e, f - 1, 0x11, 0x11, 1);
    }
    text_colour = 0xdc;
    draw_text(load_text(0x1236), 0x23, 0x46, 0);
    draw_text(load_text(0x1237), 0xf0, 0x46, 0);
    draw_text(load_text(0x1238), 0x181, 0x46, 0);
    draw_text(load_text(0x1239), 0x1d1, 0x46, 0);
    draw_text(load_text(0x123a), 0x209, 0x46, 0);
    draw_text(load_text(0x123b), 0x233, 0x46, 0);
    text_colour = 0xdc;
    draw_text(load_text(0x123c), 0x29, 0x145, 0);
    text_colour = 0xb;
    for (this_loop = 0; this_loop < 0xd; this_loop = this_loop + 1) {
        f = this_loop * 0x12 + 0x57;
        draw_half_size_picture(teams[this_loop].logo, 0x20d, f, 0x20, 0x20, graphics_buffer);
        draw_picture(teams[this_loop].engine, 0x1db, f, 0x10, 0x10, graphics_buffer + 0xa000);
        draw_picture(teams[this_loop].control + 2, 0x23f, f, 0x10, 0x10, page_button_pictures);
        draw_box(0x181, f, 0x4f, 0x11, 1);
        draw_text(country_names[teams[this_loop].home_country], 0x184, f + 1, 0);
    }
}
