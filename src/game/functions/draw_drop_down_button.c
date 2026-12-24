/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00448940.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern char text_buffer[];
extern char text_colour;
extern char panel_pictures;
extern char ui_mode;
extern int app_instance;
extern int drop_down_menu_strings[];
extern unsigned char * country_names[];
extern unsigned char * short_rating_bars[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void draw_drop_down_button(int control, int line)
{
    int i;
    int x_9;
    int the_control_value;
    int this_string_id;
    int j;
    int k;
    int inner_tiles;

    i = page_controls[control].left;
    j = page_controls[control].top;
    inner_tiles = ((page_controls[control].right - i) >> 5) - 3;
    the_control_value = page_controls[control].value;
    if (ui_mode == '\n') {
        i = panel_controls[control].left;
        j = panel_controls[control].top;
        inner_tiles = ((panel_controls[control].right - i) >> 5) - 3;
        the_control_value = panel_controls[control].value;
    }
    x_9 = i;
    draw_shadowed_picture(0x16, i, j, 0x20, 0x20, &panel_pictures);
    i += 0x20;
    draw_shadowed_picture(0xc, i, j, 0x20, 0x20, &panel_pictures);
    for (k = 0; k < inner_tiles; k = k + 1) {
        i += 0x20;
        draw_shadowed_picture(0xd, i, j, 0x20, 0x20, &panel_pictures);
    }
    i += 0x20;
    draw_shadowed_picture(0xe, i, j, 0x20, 0x20, &panel_pictures);
    text_colour = 0xb;
    this_string_id = drop_down_menu_strings[the_control_value] + line;
    if (the_control_value == 0xf) {
        draw_text(country_names[line], x_9 + 0x2a, j + 6, 0);
    }
    else if (drop_down_menu_strings[the_control_value] == 0) {
        draw_text(short_rating_bars[line], x_9 + 0x2a, j + 6, 0);
    }
    else {
        draw_text(load_text(this_string_id), x_9 + 0x2a, j + 6, 0);
    }
}
