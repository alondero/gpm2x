/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044eb90.

#include "control.h"

extern char race_button_pictures[];
extern char page_text[];
extern int toolbar_pictures;
extern int focused_control;
extern char tick_cross_pictures[];
extern char panel_buttons_20[];
extern char text_colour;
extern char panel_pictures[];
extern int icon_bar_pictures;
extern int large_buttons;
extern int draw_text();
extern int draw_line();
extern int draw_picture();
extern int draw_shadowed_picture();
extern int draw_tinted_picture();
extern int draw_toolbar_button();
extern int refresh_area();
extern int show_area();
extern int draw_red_button();
extern int draw_page_text_field();

void draw_control(int control, int flags)
{
    int the_control_width;
    int h;
    int flag_2;
    int the_tiles;
    int picture_6;
    int flag_a;
    int top_9;
    int left_8;
    int height;
    int f;
    int x_2;
    int j;

    f = page_controls[control].left;
    h = page_controls[control].top;
    the_tiles = page_controls[control].tiles;
    x_2 = f;
    flag_a = 0;
    flag_2 = 0;
    if (control == -1 || control == 0x270f || ((page_controls[control].flags & 1) != 0 && (page_controls[control].flags & 2) == 0)) {
    }
    else {
        if (page_controls[control].type != 4 && page_controls[control].type != 9 && page_controls[control].type != 0xa) {
            left_8 = page_controls[control].left;
            top_9 = page_controls[control].top;
            the_control_width = page_controls[control].right - left_8;
            height = page_controls[control].bottom - top_9;
            if ((flags & 0x40) != 0) {
                picture_6 = page_controls[control].pressed_picture;
                flag_a = 1;
                flag_2 = 1;
            }
            else {
                picture_6 = page_controls[control].picture;
            }
            if (page_controls[control].type == 8 || page_controls[control].type == 0x10 || page_controls[control].type == 0x20) {
                draw_shadowed_picture(picture_6, f, h, 0x14, 0x14, (int)panel_buttons_20);
                if ((flags & 4) != 0) {
                    return;
                }
                show_area(page_controls[control].left, page_controls[control].top, 0x14, 0x14);
                return;
            }
            else {
                if (page_controls[control].type == 0x11) {
                    draw_shadowed_picture(picture_6, f, h, 0x1e, 0x1c, (int)race_button_pictures);
                    if ((flags & 4) != 0) {
                        return;
                    }
                    show_area(page_controls[control].left, page_controls[control].top, page_controls[control].right, 0x1e);
                    return;
                }
                else {
                    if (page_controls[control].type == -0x8000) {
                        draw_shadowed_picture(picture_6, f, h, page_controls[control].right - page_controls[control].left, 0x14, icon_bar_pictures);
                        if ((flags & 4) != 0) {
                            return;
                        }
                        show_area(page_controls[control].left, page_controls[control].top, page_controls[control].right, 0x14);
                        return;
                    }
                    else {
                        if (page_controls[control].type == 2 && page_controls[control].tiles == -2) {
                            if ((page_controls[control].flags & 1) != 0) {
                                return;
                            }
                            draw_shadowed_picture(picture_6, f, h, 0x20, 0x20, (int)panel_pictures);
                            if ((flags & 4) != 0) {
                                return;
                            }
                            refresh_area(page_controls[control].left, page_controls[control].top, page_controls[control].refresh_right, page_controls[control].bottom + 1);
                            return;
                        }
                        else {
                            if (page_controls[control].type == 3) {
                                draw_page_text_field(control, page_controls[control].text_x, (int)(page_text + control * 0x32), page_controls[control].pressed_picture);
                                if ((flags & 4) != 0) {
                                    return;
                                }
                                refresh_area(page_controls[control].left, page_controls[control].top, page_controls[control].refresh_right, page_controls[control].bottom + 1);
                                return;
                            }
                            else {
                                if (page_controls[control].type == 0xb) {
                                    draw_toolbar_button(control, 0);
                                    if (focused_control == control) {
                                        draw_red_button(control, flags, 0);
                                    }
                                    if ((flags & 4) != 0) {
                                        return;
                                    }
                                    show_area(page_controls[control].left, page_controls[control].top, 0x3c, 0x2c);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
            if (page_controls[control].is_picture_button == 0) {
                draw_shadowed_picture(picture_6, f, h, 0x20, 0x20, (int)panel_pictures);
                picture_6++;
                if (the_tiles > 0) {
                    for (j = 0; the_tiles > j; j++) {
                        f += 0x20;
                        draw_shadowed_picture(picture_6, f, h, 0x20, 0x20, (int)panel_pictures);
                    }
                }
                picture_6++;
                f += 0x20;
                draw_shadowed_picture(picture_6, f, h, 0x20, 0x20, (int)panel_pictures);
            }
            else {
                if (page_controls[control].value == 0x81) {
                    if (picture_6 >= 0) {
                        draw_tinted_picture(picture_6, f, h, 0x3c, 0x2c, toolbar_pictures, 0xe);
                    }
                    else {
                        draw_tinted_picture(-picture_6 - 1, f, h, 0x3c, 0x2c, large_buttons, 0xe);
                    }
                }
                else {
                    if (picture_6 >= 0) {
                        draw_shadowed_picture(picture_6, f, h, 0x3c, 0x2c, toolbar_pictures);
                    }
                    else {
                        draw_shadowed_picture(-picture_6 - 1, f, h, 0x3c, 0x2c, large_buttons);
                    }
                }
                if ((page_controls[control].flags & 2) != 0) {
                    draw_picture(0, f + 0xa, h + 4, 0x28, 0x24, (int)tick_cross_pictures);
                }
                if (focused_control == control) {
                    left_8 -= 5;
                    top_9 -= 5;
                    the_control_width += 0xa;
                    height += 0xa;
                    draw_red_button(control, flags, 0);
                }
            }
            text_colour = 0xb;
            if (page_controls[control].type == 2) {
                x_2 += 0x28;
                draw_text((int)(page_text + control * 0x32), x_2, h + 8, 0xb);
            }
            else {
                x_2 = page_controls[control].text_x + flag_a;
                draw_text((int)(page_text + control * 0x32), x_2, page_controls[control].top + flag_2 + 8, 0xb);
            }
            if (page_controls[control].underline_width != 0) {
                draw_line(page_controls[control].underline_x + x_2 - 1, page_controls[control].top + flag_2 + 0x13, page_controls[control].underline_width + page_controls[control].underline_x + x_2 - 1, page_controls[control].top + flag_2 + 0x13, 0xa);
                draw_line(page_controls[control].underline_x + x_2, page_controls[control].top + flag_2 + 0x14, page_controls[control].underline_width + page_controls[control].underline_x + x_2, page_controls[control].top + flag_2 + 0x14, 0xb);
            }
        }
        if ((flags & 4) != 0) {
        }
        else {
            refresh_area(page_controls[control].left, page_controls[control].top, page_controls[control].refresh_right, page_controls[control].bottom + 4);
        }
    }
}
