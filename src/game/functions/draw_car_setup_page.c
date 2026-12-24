/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046ac90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int control_count;
int draw_text();
int text_width(int text, unsigned int font);
int draw_page_background(char background);
int draw_control(int control, unsigned int flags);
int draw_car_name_button(int redraw);
int draw_mechanics_bar(unsigned int x, unsigned int y, unsigned int redraw);
int draw_gear_ratios(int redraw);
int draw_tyre_pressure(int page_kind, int redraw);
int draw_wing_angles(int page_kind, int redraw);
int draw_chassis_weight(int team, int seat, int x, int y, int redraw);
int draw_page_title(void);
int draw_ballast_marker(int redraw);
int draw_brake_balance(int redraw);
int draw_suspension_choices(int choice, int redraw);

void draw_car_setup_page(void)
{
    int control;
    int this_temp;

    draw_page_background(0x5c);
    draw_page_title();
    draw_gear_ratios(0);
    draw_wing_angles(4, 0);
    draw_tyre_pressure(4, 0);
    draw_brake_balance(0);
    draw_ballast_marker(0);
    draw_suspension_choices(0xffffffff, 0);
    text_colour = 0xb;
    draw_text(load_text(0x3aca), 0x179, 0x1c, 0);
    draw_text(load_text(0x3ac8), 0x1c0 - text_width(load_text(0x3ac8), 0), 0x2b, 0);
    draw_text(load_text(0x3ac9), 0x1c0 - text_width(load_text(0x3ac9), 0), 0x9f, 0);
    text_colour = 0xb;
    draw_text(load_text(0x1a18), 0x1b, 0x137, 0);
    draw_text(load_text(0x1a12), 0x139, 0x137, 0);
    draw_text(load_text(0x1a19), 0xb7, 0x137, 0);
    draw_car_name_button(0);
    draw_chassis_weight(page_choice_1, page_choice_2, 0x15b, 0x19b, 0);
    draw_mechanics_bar(0x56, 0x3a, 0);
    if (page_context == 6) {
        for (control = 5; control < control_count; control = control + 1) {
            if (page_controls[control].type == 3) {
                this_temp = page_controls[control].flags;
                page_controls[control].flags = 0;
                draw_control(control, 4);
                page_controls[control].flags = this_temp;
            }
        }
    }
}
