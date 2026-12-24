/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005242b0.

#include "course.h"

extern char track_path[];
extern int track_picture;
extern int main_window;
extern int show_message();
extern int pit_course_from_picture();

void course_from_picture(void)
{
    int direction;
    int n;
    int pixel_4;
    int side_flag;
    int speed;
    int speed_steps[5];
    short *path;

    path = (short *)(track_path + 4);
    speed_steps[0] = 0x55f0;
    speed_steps[1] = 0x4a38;
    speed_steps[2] = 0x3e80;
    speed_steps[3] = 0x32c8;
    speed_steps[4] = 0x2710;
    n = 0;
    side_flag = 1;
    speed = speed_steps[0];
    direction = 0;
    if (show_message(main_window, "Are you sure. This clear out all information in the data file?", "Track Edit", 1) == 2) {
    }
    else {
        for (; ; n++) {
            if (*path == 0) {
                course.point_count = n;
                return;
            }
            course.points[n].x = *path;
            path++;
            course.points[n].y = *path;
            path++;
            course.points[n].marker = 0;
            pixel_4 = *(unsigned char *)(course.points[n].y * 0x280 + course.points[n].x + track_picture);
            if (pixel_4 >= 0x61 && pixel_4 <= 0x68) {
                direction = pixel_4 - 0x61;
            }
            else {
                if (pixel_4 >= 0x69 && pixel_4 <= 0x6d) {
                    speed = speed_steps[pixel_4 - 0x69];
                }
                else {
                    if (pixel_4 == 0x70) {
                        course.pit_entry = n;
                        pit_course_from_picture();
                    }
                    else {
                        if (pixel_4 >= 0x71 && pixel_4 <= 0x73) {
                            course.points[n].marker = pixel_4;
                        }
                        else {
                            if (pixel_4 == 0x75) {
                                side_flag = 1 - side_flag;
                            }
                        }
                    }
                }
            }
            course.points[n].is_visible = side_flag;
            course.points[n].speed = speed;
            course.points[n].heading = direction;
        }
    }
}
