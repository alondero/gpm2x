/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f7070.

#include "course.h"
#include "car.h"

extern int course_mark_y;
extern int course_mark_drawn;
extern int course_mark_x;
extern short follow_colour;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int restore_area(int x, int y, int width, int height);

void draw_car_on_course(unsigned int car, int show)
{
    int y;
    int x;

    if ((((cars[car].state != CAR_FINISHED) &&
        (cars[car].state != CAR_OUT)) &&
        (cars[car].state != CAR_IN_GARAGE)) &&
        (cars[car].state != CAR_NOT_IN_SESSION)) {
        if (((cars[car].state == CAR_IN_PIT_LANE) ||
            (cars[car].state == CAR_IN_PITS_UNUSED)) ||
            (cars[car].state == CAR_IN_PIT)) {
            x = (course.pit_points[cars[car].pit_position].x *
                0x10b) / 0x280 + 0x18;
            y = (course.pit_points[cars[car].pit_position].y *
                0x93) / 0x1cc + 0x23;
        }
        else {
            if ((((int)cars[car].track_position >> 1) + 0xc >= (int)course.point_count)
                || (cars[car].track_position < 0xc)) {
                x = (course.points[0].x * 0x10b) / 0x280 + 0x18;
                y = (course.points[0].y * 0x93) / 0x1cc + 0x23;
            }
            else {
                x = (course.points[(int)cars[car].track_position >> 1].x
                    * 0x10b) / 0x280 + 0x18;
                y = (course.points[(int)cars[car].track_position >> 1].y
                    * 0x93) / 0x1cc + 0x23;
            }
        }
        if (course_mark_drawn != 0) {
            restore_area(course_mark_x - 0xe, course_mark_y - 0xe, 0x1c, 0x1c);
        }
        if (show == 0) {
            follow_colour = 0xdc;
            draw_line(x - 4, y - 4, x + 4, y + 4, follow_colour);
            draw_line(x + 4, y - 4, x - 4, y + 4, (int)follow_colour);
            x = x - 1;
            draw_line(x - 4, y - 4, x + 4, y + 4, (int)follow_colour);
            draw_line(x + 4, y - 4, x - 4, y + 4, (int)follow_colour);
            course_mark_x = x;
            course_mark_y = y;
            course_mark_drawn = 1;
        }
    }
}
