/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f6ce0.

#include "place.h"
#include "course.h"
#include "car.h"

extern int draw_line();
extern int fill_rectangle();
extern struct map_point point_beside_car();

void draw_course(void)
{
    int j;
    struct map_point the_side;
    int top_9;
    int bottom_2;
    int this_split_two;
    int this_left;
    int this_right;
    int the_heading;
    int first_third;
    struct course_point *pit_point;
    int marker;
    struct map_point saved_place;

    j = 0;
    first_third = course.point_count / 3;
    this_split_two = course.point_count * 2 / 3;
    pit_point = course.pit_points;
    for (j = 0; course.pit_point_count > j; j++) {
        this_left = pit_point->x * 0x10b / 0x280 + 0x18;
        top_9 = pit_point->y * 0x93 / 0x1cc + 0x23;
        fill_rectangle(this_left, top_9, this_left + 2, top_9 + 2, 0xa0);
        pit_point++;
    }
    pit_point = course.points;
    for (j = 0; course.point_count > j; j++) {
        this_left = pit_point->x * 0x10b / 0x280 + 0x18;
        top_9 = pit_point->y * 0x93 / 0x1cc + 0x23;
        fill_rectangle(this_left, top_9, this_left + 2, top_9 + 2, 0x19);
        pit_point++;
    }
    for (j = 0; j < 3; j++) {
        switch (j) {
        case 0:
            marker = 0;
            break;
        case 1:
            marker = first_third;
            break;
        case 2:
            marker = this_split_two;
            break;
        }
        saved_place.x = cars[0].x;
        saved_place.y = cars[0].y;
        the_heading = cars[0].heading;
        cars[0].x = course.points[marker].x;
        cars[0].y = course.points[marker].y;
        cars[0].heading = course.points[marker].heading;
        the_side = point_beside_car(0, 0xa);
        this_right = the_side.x * 0x10b / 0x280 + 0x18;
        bottom_2 = the_side.y * 0x93 / 0x1cc + 0x23;
        the_side = point_beside_car(0, -0xa);
        this_left = the_side.x * 0x10b / 0x280 + 0x18;
        top_9 = the_side.y * 0x93 / 0x1cc + 0x23;
        draw_line(this_left, top_9, this_right, bottom_2, 0x40);
        draw_line(this_left + 1, top_9, this_right + 1, bottom_2, 0xdc);
        draw_line(this_left + 1, top_9, this_right + 1, bottom_2, 0x40);
        draw_line(this_left + 2, top_9, this_right + 2, bottom_2, 0x40);
        cars[0].x = saved_place.x;
        cars[0].y = saved_place.y;
        cars[0].heading = the_heading;
    }
}
