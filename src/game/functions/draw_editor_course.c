/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00524cf0.

#include "course.h"

extern int editor_left_position;
extern int editor_right_position;
extern int glyph_index;
int draw_pixel(int x, int y);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int push_window(int window);
int pop_window(void);

void draw_editor_course(int redraw)
{
    int the_editor_left_position;
    short *point;

    point = (short *)((int)course.points);
    if (redraw != 0) {
        push_window(0);
    }
    glyph_index = 0xb;
    for (the_editor_left_position = 0; the_editor_left_position < course.point_count;
        the_editor_left_position = the_editor_left_position + 1, point = point + 7) {
        draw_pixel((int)*point, (int)point[1]);
    }
    point = (short *)((int)&course.points[editor_left_position]);
    glyph_index = 10;
    if (editor_left_position <= editor_right_position) {
        for (the_editor_left_position = editor_left_position; editor_right_position >= the_editor_left_position;
            the_editor_left_position = the_editor_left_position + 1, point = point + 7) {
            draw_pixel((int)*point, (int)point[1]);
        }
    }
    else {
        for (the_editor_left_position = editor_left_position; editor_right_position >= the_editor_left_position;
            the_editor_left_position = the_editor_left_position + 1, point = point + 7) {
            draw_pixel((int)*point, (int)point[1]);
        }
        for (the_editor_left_position = editor_left_position; editor_right_position >= the_editor_left_position;
            the_editor_left_position = the_editor_left_position + 1, point = point + 7) {
            draw_pixel((int)*point, (int)point[1]);
        }
    }
    if (redraw != 0) {
        show_area(0, 0, 0x280, 0x1cc);
        pop_window();
    }
}
