/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00444fd0.

#include "control.h"
#include "settings.h"

extern int page_flags;
extern int page_choice_2;
extern int page_choice_3;
extern int page_choice_1;
extern int mouse_x;
extern int mouse_y;
extern char ui_mode;
extern int panel_flags;
extern int mouse_is_inside();
extern int draw_main_button();
extern int show_area();
extern int restore_area();

void drag_main_button(void)
{
    int unread;
    int r;
    int counter_k;
    int b;
    int y_a;
    int area_bottom_5;
    int x_p;
    int area_right_5;
    int this_y;
    int the_button_y;
    int this_start_x;
    int the_button_x;

    if (flag_is_set(1)) {
        unread = 0x270f;
        counter_k = -1;
        for (r = 0; r < 0xb; r++) {
            if ((char)mouse_is_inside(settings.main_button_x[r], settings.main_button_y[r], settings.main_button_x[r] + 0x3c, settings.main_button_y[r] + 0x2c) != 0) {
                counter_k = r;
                break;
            }
        }
        page_choice_1 = counter_k;
        page_choice_2 = mouse_x - settings.main_button_x[counter_k];
        page_choice_3 = mouse_y - settings.main_button_y[counter_k];
    }
    if (page_choice_1 != -1) {
        this_y = settings.main_button_y[page_choice_1];
        this_start_x = settings.main_button_x[page_choice_1];
        restore_area(this_start_x, this_y, 0x3c, 0x2c);
        the_button_x = mouse_x - page_choice_2;
        the_button_y = mouse_y - page_choice_3;
        the_button_x = (the_button_x < 0x242 ? the_button_x : 0x242) > 0 ? (the_button_x < 0x242 ? the_button_x : 0x242) : 0;
        the_button_y = (the_button_y < 0x19c ? the_button_y : 0x19c) > 0x16 ? (the_button_y < 0x19c ? the_button_y : 0x19c) : 0x16;
        settings.main_button_x[page_choice_1] = the_button_x;
        settings.main_button_y[page_choice_1] = the_button_y;
        x_p = the_button_x < this_start_x ? the_button_x : this_start_x;
        y_a = the_button_y < this_y ? the_button_y : this_y;
        area_right_5 = (the_button_x > this_start_x ? the_button_x : this_start_x) + 0x3c;
        area_bottom_5 = (the_button_y > this_y ? the_button_y : this_y) + 0x2c;
        for (b = 0; b < 0xb; b++) {
            if ((settings.main_button_x[b] >= x_p && settings.main_button_x[b] <= area_right_5) || (settings.main_button_y[b] >= y_a && settings.main_button_y[b] <= area_bottom_5) || (settings.main_button_x[b] + 0x3c >= x_p && settings.main_button_x[b] + 0x3c <= area_right_5) || (settings.main_button_y[b] + 0x2c >= y_a && settings.main_button_y[b] + 0x2c <= area_bottom_5) || page_choice_1 != b) {
                draw_main_button(b);
            }
        }
        draw_main_button(page_choice_1);
        show_area(x_p, y_a, area_right_5 - x_p, area_bottom_5 - y_a);
    }
}
