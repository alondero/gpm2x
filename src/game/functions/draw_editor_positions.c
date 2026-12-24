/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005250f0.

#include "course.h"

extern int editor_left_position;
extern int editor_right_position;
extern char car_pictures;
extern char small_pictures;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_editor_positions(int redraw)
{
    char text [32];

    if (redraw != 0) {
        restore_area(0x14, 0x73, 0x6e, 0x46);
    }
    draw_picture((int)course.points[editor_left_position].heading, 0x14, 0x73, 8, 8, &car_pictures);
    draw_picture((int)course.points[editor_right_position].heading, 0x14, 0x91, 8, 8, &car_pictures);
    draw_picture((int)course.points[editor_left_position].heading, 0x28, 0x73, 8, 8, &car_pictures);
    draw_picture((int)course.points[editor_right_position].heading, 0x28, 0x91, 8, 8, &car_pictures);
    draw_number((int)course.points[editor_left_position].marker, 0x3c, 0x73, 0);
    draw_number((int)course.points[editor_right_position].marker, 0x3c, 0x91, 0);
    draw_picture(course.points[editor_left_position].is_visible != 0, 100, 0x73, 0x14, 0x14, &small_pictures)
        ;
    draw_picture(course.points[editor_right_position].is_visible != 0, 100, 0x91, 0x14, 0x14, &small_pictures)
        ;
    sprintf(text, "L pos = %d", editor_left_position);
    draw_text(text, 0x14, 0xa7, 0);
    sprintf(text, "R pos = %d", editor_right_position);
    draw_text(text, 0x78, 0xa7, 0);
    sprintf(text, "Total = %d", (int)course.point_count);
    draw_text(text, 0xdc, 0xa7, 0);
    if (redraw != 0) {
        show_area(0x14, 0x73, 200, 100);
    }
}
