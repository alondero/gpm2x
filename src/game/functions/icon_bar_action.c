/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00450ad0.

#include "control.h"

extern int active_control;
extern int icon_label_is_shown;
extern int icon_label_x;
extern int icon_label_y;
extern int icon_label;
extern char icon_button;
extern int page_event;
extern int icon_bar_pictures;
extern int panel_flags;
extern int page_flags;
extern char ui_mode;
extern int icon_at_mouse;
extern int panel_event;
extern int last_icon;
extern unsigned char last_icon_button;
extern int main_window;
extern int draw_picture();
extern int show_area();
extern int icon_bar_choice();
extern int hide_control_label();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void icon_bar_action(void)
{
    int first_control;
    int this_flag;

    if (page_controls[active_control].value > 0xc8) {
        if (event_is(4)) {
            if (icon_at_mouse == icon_label && icon_at_mouse != -1) {
                this_flag = 1;
            }
            else {
                this_flag = 0;
            }
            hide_control_label();
            if (icon_at_mouse != -1) {
                draw_picture(page_controls[last_icon].pressed_picture, page_controls[last_icon].left, page_controls[last_icon].top, 0x14, 0x14, icon_bar_pictures);
                show_area(page_controls[last_icon].left, page_controls[last_icon].top, 0x14, 0x14);
            }
            if (this_flag != 0) {
                last_icon = icon_at_mouse + 1;
                if (last_icon >= 0 && last_icon <= 0x30) {
                    if (last_icon == 0x2a) {
                        last_icon = last_icon_button;
                        last_icon_button = icon_button;
                        icon_button = *(char *)&last_icon;
                    }
                    else {
                        last_icon_button = icon_button;
                        icon_button = *(char *)&last_icon;
                    }
                    icon_bar_choice(last_icon);
                }
                icon_at_mouse = -1;
                return;
            }
            else {
                icon_at_mouse = -1;
            }
        }
        if (event_is(1)) {
            first_control = active_control;
            hide_control_label();
            active_control = first_control;
            SetTimer(main_window, 0xc, 0x1f4, 0);
            icon_label = page_controls[active_control].value - 0xc9;
            icon_label_x = page_controls[active_control].left;
            icon_label_y = page_controls[active_control].top;
            icon_label_is_shown = 1;
        }
        if (event_is(5)) {
            icon_at_mouse = page_controls[active_control].value - 0xc9;
            icon_label = icon_at_mouse;
            last_icon = active_control;
            icon_label_x = page_controls[active_control].left;
            icon_label_y = page_controls[active_control].top;
            icon_label_is_shown = 1;
        }
        if ((flag_is_set(4) || event_is(5)) && icon_at_mouse != -1 && icon_at_mouse == icon_label && !event_is(3)) {
            draw_picture(page_controls[last_icon].picture, page_controls[last_icon].left, page_controls[last_icon].top, 0x14, 0x14, icon_bar_pictures);
            show_area(page_controls[last_icon].left, page_controls[last_icon].top, 0x14, 0x14);
        }
        if (event_is(3)) {
            hide_control_label();
            if (icon_at_mouse != -1 && icon_at_mouse == icon_label) {
                draw_picture(page_controls[last_icon].pressed_picture, page_controls[last_icon].left, page_controls[last_icon].top, 0x14, 0x14, icon_bar_pictures);
                show_area(page_controls[last_icon].left, page_controls[last_icon].top, 0x14, 0x14);
            }
        }
    }
    else {
        if (page_controls[active_control].value > 0x64) {
            active_control = page_controls[active_control].value - 0x64;
            if (active_control >= 0 && active_control <= 0x30) {
                if (active_control == 0x2a) {
                    active_control = last_icon_button;
                    last_icon_button = icon_button;
                    icon_button = *(char *)&active_control;
                }
                else {
                    last_icon_button = icon_button;
                    icon_button = *(char *)&active_control;
                }
                icon_bar_choice(active_control);
            }
        }
    }
}
