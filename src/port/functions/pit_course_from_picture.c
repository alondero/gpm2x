/* Replaces src/game/functions/pit_course_from_picture.c.
 *
 * Changed: the original reads the local variable x_2 before it has a value. It and the_y start outside the picture
 * here: no point comes before the first one.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "course.h"

extern unsigned int glyph_index;
extern unsigned int track_picture;
int draw_pixel(int x, int y);

void pit_course_from_picture(void)
{
    int g;
    int flag_j;
    int x_2 = -1;
    int count_8;
    int the_y = -1;
    int last_heading;
    int this_track_colour;
    int a;
    int b;
    int this_count;
    int j;
    int count;

    last_heading = 0;
    flag_j = 0;
    count_8 = 0;
    count = 0;
    g = (int)course.points[course.pit_entry].x;
    j = (int)course.points[course.pit_entry].y;
    last_heading = course.points[course.pit_entry].heading;
    this_count = 0;
    glyph_index = 0xdc;
    do {
        flag_j = 1;
        for (a = g - 1; a < g + 2; a = a + 1) {
            for (b = j - 1; b < j + 2; b = b + 1) {
                if ((a == g) && (j == b)) {
                    continue;
                }
                if ((a == x_2) && (b == the_y)) {
                    continue;
                }
                this_track_colour = (unsigned short)*(unsigned char *)(b * 0x280 + a + track_picture);
                if (((this_track_colour == 0x6e) || (this_track_colour == 0x69)) || ((this_track_colour >= 0x61 && (this_track_colour <= 0x68)))) {
                    flag_j = 0;
                    if ((this_track_colour >= 0x61) && (this_track_colour <= 0x68)) {
                        last_heading = this_track_colour - 0x61;
                    }
                    else {
                        if ((this_track_colour == 0x69) && (count_8 < 0xf)) {
                            course.pit_places[count_8] = (short)this_count;
                            count_8 = count_8 + 1;
                        }
                    }
                    course.pit_points[this_count].x = (short)a;
                    course.pit_points[this_count].y = (short)b;
                    course.pit_points[this_count].heading = last_heading;
                    course.pit_points[this_count].speed = 0x46;
                    course.pit_points[this_count].is_visible = 0;
                    this_count = this_count + 1;
                    draw_pixel(g, j);
                    x_2 = g;
                    the_y = j;
                    g = a;
                    j = b;
                    a = a + 2;
                    b = b + 2;
                    count = count + 1;
                    break;
                }
                if ((this_track_colour == 0x73) || (this_track_colour == 0x60)) {
                    course.pit_point_count = count;
                }
            }
        }
    } while (flag_j == 0);
}
