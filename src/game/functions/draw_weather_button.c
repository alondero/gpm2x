/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052c510.

#include "window.h"
#include "control.h"

extern int page_draw;
void draw_race_page();
int find_control();
int weather_button_picture();
void draw_control();

void draw_weather_button(int apply, unsigned int flags)
{
    int this_pair;
    int control;

    if (page_draw == (int)draw_race_page) {
        control = find_control(0x1f);
    } else {
        control = find_control(0x25);
    }
    if (control != -1) {
        this_pair = weather_button_picture();
        page_controls[control].pressed_picture = this_pair - 1;
        page_controls[control].picture = this_pair;
        windows[0].controls[control].pressed_picture = page_controls[control].pressed_picture;
        windows[0].controls[control].picture = page_controls[control].picture;
        if (apply != 0) {
            draw_control(control, flags < 1 ? 4 : 0);
        }
    }
}
