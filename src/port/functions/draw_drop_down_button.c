/* Replaces src/game/functions/draw_drop_down_button.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders drop-down combo buttons with a
 * vector downward chevron button and recessed frosted glass field via hud.c. A rating is drawn as stars, which no font of
 * Windows has.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "../button_icons.h"
#include "../hud_bridge.h"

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
    int total_w;

    i = page_controls[control].left;
    j = page_controls[control].top;
    total_w = page_controls[control].right - i;
    inner_tiles = (total_w >> 5) - 3;
    the_control_value = page_controls[control].value;
    if (ui_mode == '\n') {
        i = panel_controls[control].left;
        j = panel_controls[control].top;
        total_w = panel_controls[control].right - i;
        inner_tiles = (total_w >> 5) - 3;
        the_control_value = panel_controls[control].value;
    }
    this_string_id = drop_down_menu_strings[the_control_value] + line;

    if (option(OPTION_VECTOR_UI)) {
        const char *lbl;
        if (the_control_value == 0xf) {
            lbl = (const char *)country_names[line];
        }
        else if (drop_down_menu_strings[the_control_value] == 0) {
            lbl = (const char *)short_rating_bars[line];
        }
        else {
            lbl = (const char *)load_text(this_string_id);
        }
        hud_add_dropdown_button(hud_current_window_handle(), i, j, (inner_tiles + 3) * 0x20, 0x1a, "");
        if (!draw_rating((const unsigned char *)lbl, i + 0x2a, j + 6)) {
            hud_add_dropdown_button(hud_current_window_handle(), i, j, (inner_tiles + 3) * 0x20, 0x1a, lbl);
        }
        return;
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
