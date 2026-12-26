/* Replaces src/game/functions/draw_toolbar_menu_row.c.
 *
 * Changed: when OPTION_VECTOR_UI or OPTION_MODERN_HUD is enabled, renders smooth HD
 * translucent glass / highlighted row backgrounds to the right of each 16x16 icon so
 * the original icons stay intact while the menu looks crisp and modern.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "../hud_bridge.h"

extern char menu_row;
extern int toolbar_menu_strings[];
extern unsigned short menu_top;
extern int toolbar_menu_pictures;
extern unsigned char drop_down_menu;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int app_instance;
extern unsigned int toolbar_menu_first_picture;
extern unsigned short menu_left;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int shade_area(int x, int y, int width, int height, int shade);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(int x, int y, int width, int height);

void draw_toolbar_menu_row(int row, int redraw)
{
    int this_picture;
    int i;
    int j;
    int the_string_id;
    int the_copy;
    int the_width;

    the_string_id = toolbar_menu_strings[(unsigned int)drop_down_menu] + row;
    i = (unsigned int)menu_left + 1;
    j = (row * 0x10) + (unsigned int)menu_top + 1;
    the_width = (panel_controls[0].right - i) - 2;
    the_copy = j;
    this_picture = row * 2 + toolbar_menu_first_picture;
    if (menu_row != row) {
        shade_area(i, j, the_width, 0x10, 0x600);
        draw_shadowed_picture(this_picture + 1, i, j, 0x10, 0x10, &toolbar_menu_pictures);
        if (option(OPTION_MODERN_FONTS) && (option(OPTION_VECTOR_UI) || option(OPTION_MODERN_HUD))) {
            if (the_width > 17) {
                hud_add_menu_row(hud_current_window_handle(), i + 17, j, the_width - 17, 0x10, 0);
            }
        }
        text_colour = 0xb;
    }
    else {
        fill_area(i, j, the_width, 0x10, 0xb);
        draw_shadowed_picture(this_picture, i, j, 0x10, 0x10, &toolbar_menu_pictures);
        if (option(OPTION_MODERN_FONTS) && (option(OPTION_VECTOR_UI) || option(OPTION_MODERN_HUD))) {
            if (the_width > 17) {
                hud_add_menu_row(hud_current_window_handle(), i + 17, j, the_width - 17, 0x10, 1);
            }
        }
        text_colour = 10;
    }
    draw_text(load_text(the_string_id), i + 0x15, j, 0);
    if (redraw != 0) {
        show_area(i, j, the_width, 0x10);
    }
}
