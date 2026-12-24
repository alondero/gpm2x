/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004823f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "control.h"

extern unsigned int race_buttons_held;
extern unsigned char race_button_pictures;
extern unsigned int race_buttons_need_draw;
extern short race_view_on;
extern unsigned short race_flags;
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int find_control(int value);
int window_is_open(int kind);

void draw_race_buttons(unsigned int unused_button, int redraw)
{
    int the_index;
    int this_sprite;

    if ((short)race_view_on == 0) {
        return;
        goto LAB_0048242e;
    }
    if (race_buttons_held != 0) {
        race_buttons_need_draw = 1;
        return;
    }
LAB_0048242e:
    the_index = find_control(0xb);
    if ((the_index != -1) && (((page_controls[the_index].flags & 1) == 1) == 0)) {
        this_sprite = 0xd;
        if (window_is_open(3) != 0) {
            this_sprite = this_sprite - 1;
        }
        draw_shadowed_picture(this_sprite, page_controls[the_index].left,
            page_controls[the_index].top, 0x1e, 0x1c, &race_button_pictures);
        if (redraw != 0) {
            show_area(page_controls[the_index].left,
                page_controls[the_index].top, 0x1e, 0x1c);
        }
    }
NEXT0:
    the_index = find_control(10);
    if ((the_index != -1) && (((page_controls[the_index].flags & 1) == 1) == 0)) {
        this_sprite = 0xb;
        if (window_is_open(5) != 0) {
            this_sprite = this_sprite - 1;
        }
        draw_shadowed_picture(this_sprite, page_controls[the_index].left,
            page_controls[the_index].top, 0x1e, 0x1c, &race_button_pictures);
        if (redraw != 0) {
            show_area(page_controls[the_index].left,
                page_controls[the_index].top, 0x1e, 0x1c);
        }
    }
NEXT1:
    the_index = find_control(0xc);
    if ((the_index != -1) && (((page_controls[the_index].flags & 1) == 1) == 0)) {
        this_sprite = 0xf;
        if (window_is_open(6) != 0) {
            this_sprite = this_sprite - 1;
        }
        draw_shadowed_picture(this_sprite, page_controls[the_index].left,
            page_controls[the_index].top, 0x1e, 0x1c, &race_button_pictures);
        if (redraw != 0) {
            show_area(page_controls[the_index].left,
                page_controls[the_index].top, 0x1e, 0x1c);
        }
    }
NEXT2:
    the_index = find_control(0x1b);
    if ((the_index != -1) && (((page_controls[the_index].flags & 1) == 1) == 0)) {
        this_sprite = 0x2f;
        if (window_is_open(1) != 0) {
            this_sprite = this_sprite - 1;
        }
        draw_shadowed_picture(this_sprite, page_controls[the_index].left,
            page_controls[the_index].top, 0x1e, 0x1c, &race_button_pictures);
        if (redraw != 0) {
            show_area(page_controls[the_index].left,
                page_controls[the_index].top, 0x1e, 0x1c);
        }
    }
NEXT3:
    the_index = find_control(0x10);
    if ((the_index != -1) && (((page_controls[the_index].flags & 1) == 1) == 0)) {
        this_sprite = 0x11;
        if ((race_flags & 0x10) != 0) {
            this_sprite = this_sprite - 1;
        }
        draw_shadowed_picture(this_sprite, page_controls[the_index].left,
            page_controls[the_index].top, 0x1e, 0x1c, &race_button_pictures);
        if (redraw != 0) {
            show_area(page_controls[the_index].left,
                page_controls[the_index].top, 0x1e, 0x1c);
        }
    }
NEXT4:
    the_index = find_control(0x1d);
    if (!((network.mode == 0) || (network.player == 0))) {
    }
    else {
        if (the_index != -1) {
            if ((race_flags & 0x100) != 0) {
                draw_shadowed_picture(0x25, page_controls[the_index].left,
                    page_controls[the_index].top, 0x1e, 0x1c, &race_button_pictures);
            }
            else {
                draw_shadowed_picture(0x24, page_controls[the_index].left,
                    page_controls[the_index].top, 0x1e, 0x1c, &race_button_pictures);
            }
            if (redraw != 0) {
                show_area(page_controls[the_index].left,
                    page_controls[the_index].top, 0x1e, 0x1c);
            }
        }
    }
LAB_0048283b:
    ;
}
