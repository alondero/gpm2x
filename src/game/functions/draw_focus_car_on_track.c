/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a38d0.

#include "place.h"
#include "car.h"

extern char car_pictures[];
extern short focus_car;
extern int mouse_x;
extern int mouse_y;
extern int draw_picture();
extern int show_area();
extern int restore_area();
extern struct map_point point_beside_car();

void draw_focus_car_on_track(void)
{
    int unread_2;
    struct map_point this_spot;
    int k;
    int unread_3;
    int the_unread;
    int unread_8;
    int m;

    the_unread = (int)&cars[focus_car];
    unread_3 = (int)&cars[focus_car].y;
    unread_8 = mouse_x - 4;
    unread_2 = mouse_y - 4;
    this_spot = point_beside_car(focus_car, cars[focus_car].lane_offset);
    k = this_spot.x;
    m = this_spot.y;
    restore_area(k, m, 8, 8);
    draw_picture(cars[focus_car].heading, k, m, 8, 8, (int)car_pictures);
    show_area(0, 0, 0x280, 0x1cc);
}
