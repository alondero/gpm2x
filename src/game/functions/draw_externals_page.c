/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00457870.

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
int redraw_external_part(int part_place, int redraw);
int draw_external_parts(int first, int last, int redraw);
int draw_component(int component);
int draw_page_title(void);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);

void draw_externals_page(void)
{
    int hidden_9;
    int b;
    int hidden_7;
    int the_ybase;

    hidden_9 = 0x1e240;
    hidden_7 = 0x19;
    the_ybase = -0x91;
    draw_page_background(0xb);
    draw_page_title();
    redraw_external_part(0xffffffff, 0);
    draw_external_parts(0, 6, 0);
    if (page_context == 6) {
        for (b = 0; b < 8; b = b + 1) {
            if (b + 0xb != 0x10) {
                draw_see_through_picture(b * 2 + 1, page_controls[b + 5].left,
                    page_controls[b + 5].top, 0x3c, 0x2c, page_button_pictures,
                    0x700);
            }
        }
    }
    for (b = 0; b < 8; b = b + 1) {
        draw_component(b + 0xb);
    }
    text_colour = 0xb;
    draw_text(load_text(0x19f0), 0xf, 0x60, 0);
    draw_centred_text(load_text(0x19f1), 0x5a, the_ybase + 0xf0, 0);
    draw_centred_text(load_text(0x19f2), 0x5a, the_ybase + 0x12a, 0);
    draw_centred_text(load_text(0x19f3), 0x5a, the_ybase + 0x14a, 0);
    draw_text(load_text(0x19f4), 0xf, the_ybase + 0x102, 0);
    draw_text(load_text(0x19f5), 0xf, the_ybase + 0x110, 0);
    draw_picture(0, 0x34, 0x6f, 5, 0x2c, page_button_pictures + 0xe2e0);
    draw_bar(0x32, 0xac, 0x50, 8, 0x50, 100, 4);
    if (page_context != 6) {
        draw_car_name_button(0);
    }
}
