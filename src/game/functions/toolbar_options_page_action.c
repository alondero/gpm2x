/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040f100.

#include "control.h"
#include "settings.h"
#include "text.h"

extern char title_buffer[];
extern unsigned char toolbar_choice_is_on[];
extern int panel_control;
extern unsigned char icons_on_toolbar;
extern int main_window;
extern char ui_mode;
extern char toolbar_choices[];
extern int mouse_y;
extern int page_choice_1;
extern char toolbar_old_style_choice;
extern int active_control;
extern char text_buffer[];
extern int toolbar_first_control;
extern int app_instance;
extern int load_file();
extern int show_main_page();
extern int draw_toolbar_icon_row();
extern int move_toolbar_icon();
extern int show_message();
extern int show_page_busy();
extern int draw_control();
extern int toggle_control();
extern int set_controls_on();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memset();

void toolbar_options_page_action(void)
{
    unsigned char this_count;
    struct settings saved_settings;
    int count;
    char buffer_2[48];
    int i;

    i = 0;
    switch (chosen_value()) {
    case 0xa:
        show_main_page();
        return;
    case 0xb:
        load_file("scr_cfg.scg", (int)&saved_settings, 0x76);
        icons_on_toolbar = 0;
        for (i = 0; i < 0x30; i++) {
            toolbar_choice_is_on[i * 2] = 0;
        }
        memset((int)buffer_2, 0, 0x30);
        icons_on_toolbar = 0;
        count = 0;
        for (i = 0; i < 0x30; i++) {
            if (*(unsigned char *)(buffer_2 + i) == 0) {
                set_controls_on(count + toolbar_first_control, count + toolbar_first_control, 0, 0);
                toolbar_choice_is_on[count * 2] = 0;
                count++;
            }
        }
        toolbar_old_style_choice = saved_settings.toolbar_is_old_style;
        show_page_busy(0);
        return;
    case 2:
        if (page_choice_1 == -1) {
            return;
        }
        if (page_choice_1 > 0) {
            move_toolbar_icon(-1);
            draw_toolbar_icon_row(page_choice_1, 1);
            draw_toolbar_icon_row(page_choice_1 + 1, 1);
            i = page_controls[page_choice_1 + 11].pressed_picture;
            page_controls[page_choice_1 + 11].pressed_picture = page_controls[page_choice_1 + 10].pressed_picture;
            page_controls[page_choice_1 + 10].pressed_picture = i;
            i = page_controls[page_choice_1 + 11].picture;
            page_controls[page_choice_1 + 11].picture = page_controls[page_choice_1 + 10].picture;
            page_controls[page_choice_1 + 10].picture = i;
            draw_control(page_choice_1 + 0xb, 0);
            draw_control(page_choice_1 + 0xa, 0);
        }
        return;
    case 3:
        if (page_choice_1 == -1) {
            return;
        }
        if (page_choice_1 < 0x29) {
            move_toolbar_icon(1);
            draw_toolbar_icon_row(page_choice_1, 1);
            draw_toolbar_icon_row(page_choice_1 - 1, 1);
            i = page_controls[page_choice_1 + 10].pressed_picture;
            page_controls[page_choice_1 + 10].pressed_picture = page_controls[page_choice_1 + 9].pressed_picture;
            page_controls[page_choice_1 + 9].pressed_picture = i;
            i = page_controls[page_choice_1 + 10].picture;
            page_controls[page_choice_1 + 10].picture = page_controls[page_choice_1 + 9].picture;
            page_controls[page_choice_1 + 9].picture = i;
            draw_control(page_choice_1 + 0xa, 0);
            draw_control(page_choice_1 + 9, 0);
        }
        return;
    case 1:
        this_count = 0;
        for (i = 0; i < 0x30; i++) {
            if (toolbar_choice_is_on[i * 2] != 0) {
                settings.icon_bar_icons[this_count] = toolbar_choices[i * 2];
                this_count++;
            }
        }
        for (i = this_count; i < 0xc; i++) {
            settings.icon_bar_icons[i] = 0xfa;
        }
        settings.toolbar_is_old_style = toolbar_old_style_choice;
        show_main_page();
        return;
    case 4:
        this_count = (mouse_y - 0x42) / 0x14;
        this_count = this_count + (active_control - 7) * 0xe;
        if (this_count < 0x2a && this_count != page_choice_1) {
            i = page_choice_1;
            page_choice_1 = -1;
            draw_toolbar_icon_row(i, 1);
            page_choice_1 = this_count;
            draw_toolbar_icon_row(page_choice_1, 1);
        }
        return;
    case 5:
        this_count = active_control - 0xa;
        if (this_count < 0x2a) {
            if (toolbar_choice_is_on[this_count * 2] != 0) {
                toolbar_choice_is_on[this_count * 2] = toolbar_choice_is_on[this_count * 2] ^ 1;
                icons_on_toolbar--;
                toggle_control(active_control, 0);
                draw_control(active_control, 0);
            }
            else {
                if (icons_on_toolbar < 0xa) {
                    toolbar_choice_is_on[this_count * 2] = toolbar_choice_is_on[this_count * 2] ^ 1;
                    icons_on_toolbar++;
                    toggle_control(active_control, 0);
                    draw_control(active_control, 0);
                }
                else {
                    show_message(main_window, load_text(0x21fa), load_title(0x21fb), 0);
                    return;
                }
            }
        }
        return;
    case 6:
        toolbar_old_style_choice = (unsigned char)toolbar_old_style_choice ^ 1;
        toggle_control(active_control, 0);
        draw_control(active_control, 0);
        return;
    }
}
