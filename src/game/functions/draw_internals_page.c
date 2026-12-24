/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004544d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern short page_context;
extern char text_buffer[];
extern char text_colour;
extern int page_button_pictures;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_see_through_picture(int picture, int x, int y, int width, int height, int pictures, int shade);
int draw_page_background(char background);
int draw_car_name_button(int redraw);
int redraw_internal_part(int component, int redraw);
int draw_component(int component);
int draw_page_title(void);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);

void draw_internals_page(void)
{
    int the_base;
    int component;
    int unread_value;

    unread_value = 0x1e240;
    the_base = -0x91;
    draw_page_background(0xc);
    draw_page_title();
    text_colour = 0xdc;
    if (page_context == 6) {
        for (component = 0; component < 9; component = component + 1) {
            draw_see_through_picture(component * 2 + 1, page_controls[component + 5].left,
                page_controls[component + 5].top, 0x3c, 0x2c, page_button_pictures,
                0x700);
        }
    }
    for (component = 0; component < 0xb; component = component + 1) {
        draw_component(component);
    }
    redraw_internal_part(0xffffffff, 0);
    text_colour = 0xb;
    draw_text(load_text(0x19f0), 0xf, 0x60, 0);
    draw_centred_text(load_text(0x19f1), 0x5a, the_base + 0xf0, 0);
    draw_centred_text(load_text(0x19f2), 0x5a, the_base + 0x12a, 0);
    draw_centred_text(load_text(0x19f3), 0x5a, the_base + 0x14a, 0);
    draw_text(load_text(0x19f4), 0xf, the_base + 0x102, 0);
    draw_text(load_text(0x19f5), 0xf, the_base + 0x110, 0);
    draw_picture(0, 0x34, 0x6f, 5, 0x2c, page_button_pictures + 0xe2e0);
    draw_bar(0x32, 0xac, 0x50, 8, 0x50, 100, 4);
    if (page_context != 6) {
        draw_car_name_button(0);
    }
}
