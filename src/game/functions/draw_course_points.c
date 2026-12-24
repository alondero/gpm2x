/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ab8b0.

#include "place.h"
#include "course.h"
#include "car.h"

extern int track_picture;
extern char car_pictures[];
extern int draw_picture();
extern struct map_point point_beside_car();

void draw_course_points(void)
{
    int x_j;
    int the_marker;
    int k;
    struct map_point the_place;
    struct course_point *the_course_point;
    int pixel_4;
    int y_k;

    the_course_point = course.points;
    for (k = 0; (course.point_count) > k; k++) {
        x_j = the_course_point->x;
        y_k = the_course_point->y;
        pixel_4 = *(unsigned char *)(y_k * 0x280 + x_j + track_picture);
        switch (pixel_4) {
        case 0x71:
        case 0x72:
        case 0x73:
            the_marker = pixel_4;
            break;
        }
        draw_picture(the_course_point->heading, x_j - 4, y_k - 4, 8, 8, (int)car_pictures);
        cars[0].x = x_j;
        cars[0].y = y_k;
        cars[0].heading = the_course_point->heading;
        switch (the_marker) {
        case 0x71:
            the_place = point_beside_car(0, 9);
            x_j = the_place.x;
            y_k = the_place.y;
            break;
        case 0x72:
            the_place = point_beside_car(0, -9);
            x_j = the_place.x;
            y_k = the_place.y;
            break;
        }
        draw_picture(the_course_point->heading, x_j - 4, y_k - 4, 8, 8, (int)car_pictures);
        the_course_point++;
    }
}
