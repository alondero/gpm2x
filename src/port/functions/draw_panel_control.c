/* Replaces src/game/functions/draw_panel_control.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders panel glass buttons, toggle
 * buttons, 20x20 +/-/reset controls, and picture button frames in native HD via hud.c.
 */
#include "control.h"
#include "../hud_bridge.h"

extern char panel_buttons_20;
extern char text_colour;
extern char panel_text;
extern char panel_pictures;
extern int icon_bar_pictures;
extern int panel_large_pictures;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_panel_text_field(int control, unsigned int length, unsigned int text, unsigned int flags);
int label_letter_width(unsigned char letter);

static int panel_underline_char_index(const char *label, int underline_x, int underline_w)
{
    int acc = 0, idx = 0;

    if (label == 0 || underline_w <= 0) {
        return -1;
    }
    while (label[idx] != 0) {
        if (acc >= underline_x) {
            return idx;
        }
        acc += label_letter_width((unsigned char)label[idx]);
        idx++;
    }
    return -1;
}

void draw_panel_control(int control, int flags)
{
    int x_2;
    unsigned int flag_3;
    unsigned int flag_2;
    int j;
    int i;
    int this_tiles;
    int the_picture;
    int k;
    int vec = option(OPTION_VECTOR_UI);
    void *hwnd = hud_current_window_handle();

    i = panel_controls[control].left;
    j = panel_controls[control].top;
    this_tiles = panel_controls[control].tiles;
    x_2 = i;
    flag_2 = 0;
    flag_3 = 0;
    if ((control == -1) || ((panel_controls[control].flags & 1) == 1)) return;
    if (((panel_controls[control].type != 4) &&
        (panel_controls[control].type != 9)) &&
        (panel_controls[control].type != 10)) {
        if ((flags & 0x40) != 0) {
            the_picture = panel_controls[control].pressed_picture;
            flag_2 = 1;
            flag_3 = 1;
        }
        else {
            the_picture = panel_controls[control].picture;
        }
        if (((panel_controls[control].type == 8) ||
            (panel_controls[control].type == 0x10)) ||
            (panel_controls[control].type == 0x20)) {
            if (vec) {
                int icon = panel_controls[control].type == 8 ? 1 : panel_controls[control].type == 0x10 ? 2 : 0;
                hud_add_small_button(hwnd, i, j, 0x14, 0x14, icon, (flags & 0x40) != 0);
            }
            else {
                draw_shadowed_picture(the_picture, i, j, 0x14, 0x14, &panel_buttons_20);
            }
            if ((flags & 4) != 0) goto function_end;
            refresh_area(panel_controls[control].left, panel_controls[control].top,
                panel_controls[control].refresh_right,
                panel_controls[control].bottom + 1);
            return;
        }
        else if ((panel_controls[control].type == 2) &&
            (panel_controls[control].tiles == -2)) {
            if (vec) {
                hud_add_toggle_button(hwnd, i, j, 0x20, 0x1a, (flags & 0x40) != 0,
                    (panel_controls[control].flags & 2) != 0, "", i + 0x28, j + 8, 0, 0);
            }
            else {
                draw_shadowed_picture(the_picture, i, j, 0x20, 0x20, &panel_pictures);
            }
            if ((flags & 4) != 0) goto function_end;
            refresh_area(panel_controls[control].left, panel_controls[control].top,
                panel_controls[control].refresh_right,
                panel_controls[control].bottom + 1);
            return;
        }
        else if (panel_controls[control].type == 3) {
            if ((flags & 4) != 0) {
                draw_panel_text_field(control, panel_controls[control].text_x,
                    &panel_text + control * 0x32,
                    panel_controls[control].pressed_picture);
            }
            else {
                draw_panel_text_field(control, panel_controls[control].text_x,
                    &panel_text + control * 0x32, panel_controls[control].pressed_picture | 2);
            }
            return;
        }
        if (panel_controls[control].is_picture_button == 0) {
            if (vec) {
                const char *lbl = &panel_text + control * 0x32;
                int dimmed = (panel_controls[control].flags & 2) != 0;
                if (panel_controls[control].type == 2) {
                    hud_add_toggle_button(hwnd, i, j, 0x20, 0x1a, (flags & 0x40) != 0, dimmed,
                        lbl, i + 0x28, j + 8,
                        panel_underline_char_index(lbl, panel_controls[control].underline_x, panel_controls[control].underline_width),
                        panel_controls[control].underline_width);
                }
                else {
                    int bw = (this_tiles + 2) * 0x20;
                    hud_add_glass_button(hwnd, i, j, bw, 0x1a, (flags & 0x40) != 0, 0, dimmed, lbl,
                        panel_controls[control].text_x, panel_controls[control].top + 8, 0xb,
                        panel_underline_char_index(lbl, panel_controls[control].underline_x, panel_controls[control].underline_width),
                        panel_controls[control].underline_width, 1);
                }
                if ((flags & 4) == 0) {
                    refresh_area(panel_controls[control].left, panel_controls[control].top,
                        panel_controls[control].refresh_right, panel_controls[control].bottom + 1);
                }
                return;
            }
            draw_shadowed_picture(the_picture, i, j, 0x20, 0x20, &panel_pictures);
            the_picture = the_picture + 1;
            if (0 < this_tiles) {
                for (k = 0; k < this_tiles; k = k + 1) {
                    i = i + 0x20;
                    draw_shadowed_picture(the_picture, i, j, 0x20, 0x20, &panel_pictures);
                }
            }
            the_picture = the_picture + 1;
            i = i + 0x20;
            draw_shadowed_picture(the_picture, i, j, 0x20, 0x20, &panel_pictures);
        }
        else if (panel_controls[control].type == -0x8000) {
            draw_shadowed_picture(the_picture, i, j, 0x14, 0x14, icon_bar_pictures);
        }
        else {
            draw_shadowed_picture(the_picture, i, j, 0x3c, 0x2c, panel_large_pictures);
            if (vec) {
                hud_add_picture_frame(hwnd, i, j, 0x3c, 0x2c, (flags & 0x40) != 0, 0,
                    (panel_controls[control].flags & 2) != 0);
            }
        }
        text_colour = 0xb;
        if (panel_controls[control].type == 2) {
            x_2 = x_2 + 0x28;
            draw_text(&panel_text + control * 0x32, x_2, j + 8, 0xb);
        }
        else {
            x_2 = panel_controls[control].text_x + flag_2;
            draw_text(&panel_text + control * 0x32, x_2,
                panel_controls[control].top + flag_3 + 8, 0xb);
        }
        if (panel_controls[control].underline_width != 0) {
            draw_line(panel_controls[control].underline_x + x_2 - 1,
                panel_controls[control].top + flag_3 + 0x13,
                panel_controls[control].underline_width +
                panel_controls[control].underline_x + x_2 - 1,
                panel_controls[control].top + flag_3 + 0x13, 10);
            draw_line(panel_controls[control].underline_x + x_2,
                panel_controls[control].top + flag_3 + 0x14,
                panel_controls[control].underline_width +
                panel_controls[control].underline_x + x_2,
                panel_controls[control].top + flag_3 + 0x14, 0xb);
        }
    }
    if ((flags & 4) != 0) goto function_end;
    refresh_area(panel_controls[control].left, panel_controls[control].top,
        panel_controls[control].refresh_right,
        panel_controls[control].bottom + 1);
function_end:
    ;
}
