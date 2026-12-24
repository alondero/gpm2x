/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f64d0.

#include "car.h"

extern unsigned short focus_car;
extern unsigned short view_follows_focus;
extern short view_car;
extern unsigned char session_type;
extern unsigned int pressed_key;
int refresh_helicopter_title(void);
int draw_helicopter_view(void);

void helicopter_view_key(void)
{
    int the_car;
    int car;

    switch (pressed_key) {
    case 0x25:
        if (view_follows_focus != 0) {
            view_car = focus_car;
        }
        view_follows_focus = 0;
        the_car = (int)view_car;
        car = the_car;
        do {
            the_car = the_car + 1;
            if (the_car >= 39) {
                the_car = 0;
            }
            if (cars[the_car].status == session_type) {
                break;
            }
        } while (car != the_car);
        refresh_helicopter_title();
        draw_helicopter_view();
        break;
    case 0x27:
        if (view_follows_focus != 0) {
            view_car = focus_car;
        }
        view_follows_focus = 0;
        the_car = (int)view_car;
        car = the_car;
        do {
            if (the_car-- <= 0) {
                the_car = 0x26;
            }
            if (cars[the_car].status == session_type) {
                break;
            }
        } while (car != the_car);
        refresh_helicopter_title();
        draw_helicopter_view();
        break;
    }
}
