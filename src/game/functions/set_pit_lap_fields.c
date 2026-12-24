/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00484bc0.

#include "window.h"
#include "car.h"

extern unsigned char page_text;
extern unsigned int page_draw;
extern char ui_mode;
int draw_control(int control, unsigned int flags);
int find_control(int value);
int disable_control(int control);
int enable_control(int control, int redraw);
int restore_control_area(int control, int redraw);
int draw_race_page(void);
unsigned int car_is_running(int car);
int sprintf();

void set_pit_lap_fields(int car)
{
    unsigned int this_other_control;
    int the_control;
    int i;

    i = 0;
    if ((ui_mode == 0xb) && (page_draw == (unsigned int)draw_race_page) && (windows[0].page_draw == (unsigned int)draw_race_page)){
        goto body;
    }
    goto end;
body:
    for (; i < 4; i = i + 1) {
        the_control = find_control(i + 0x37);
        this_other_control = find_control(i + 0x50);
        sprintf(&page_text + the_control * 0x32, "%d", (unsigned int)cars[car].pit_lap[i]);
        if ((car_is_running(car) == 0) || (8 <= (int)(unsigned int)cars[car].status)) {
            disable_control(this_other_control);
            disable_control(the_control);
            restore_control_area(the_control, 0);
        }
        else {
            if (cars[car].pit_lap[i] == 0xff) {
                enable_control(this_other_control, 0);
                disable_control(the_control);
                restore_control_area(the_control, 0);
            }
            else {
                disable_control(this_other_control);
                enable_control(the_control, 0);
                draw_control(the_control, 4);
            }
        }
    }
end:;
}
