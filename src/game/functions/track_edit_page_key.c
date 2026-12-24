/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00525320.

extern short track_number;
extern int active_control;
extern int panel_control;
extern char ui_mode;
extern char page_text[];
extern int editor_left_position;
extern int editor_right_position;
extern int save_file();
extern int next_page_text_field();
extern int open_race_page();
extern int course_from_picture();
extern int pit_course_from_picture();
extern int draw_editor_course();
extern int show_editor_speeds();
extern int refresh_editor_positions();
extern int atoi();
extern int sprintf();

// Below the declarations, because above them it would change the operand order.
#include "course.h"
#include "control.h"

void track_edit_page_key(void)
{
    int p;
    int entered_9;
    int speed_difference_5;
    char name_9[100];
    int next_point_5;
    int points_between_4;
    int counter_9;

    if (active_control == -1) {
        next_page_text_field(1, 2);
    }
    else {
        switch (chosen_value()) {
        case 1:
            open_race_page();
            return;
        case 2:
            entered_9 = course.points[editor_right_position].speed;
            speed_difference_5 = entered_9 - course.points[editor_left_position].speed;
            next_point_5 = editor_right_position + 1;
            counter_9 = next_point_5;
            if (speed_difference_5 >= 0 || entered_9 >= 0x35b60) {
                while (course.points[next_point_5].speed >= entered_9 && counter_9 != next_point_5) {
                    next_point_5++;
                    if (course.point_count <= next_point_5) {
                        next_point_5 = 0;
                    }
                }
            }
            else {
                while (course.points[next_point_5].speed <= entered_9 && counter_9 != next_point_5) {
                    next_point_5++;
                    if (course.point_count <= next_point_5) {
                        next_point_5 = 0;
                    }
                }
            }
            editor_left_position = editor_right_position;
            editor_right_position = next_point_5;
            draw_editor_course(1);
            show_editor_speeds();
            return;
        case 3:
            course_from_picture();
            draw_editor_course(1);
            refresh_editor_positions(1);
            return;
        case 4:
            sprintf((int)name_9, "tracks\\file%d.trd", track_number);
            save_file((int)name_9, (int)&course, 0xf63e);
            return;
        case 5:
        case 6:
            if (chosen_value() == 5) {
                next_point_5 = editor_left_position;
            }
            else {
                next_point_5 = editor_right_position;
            }
            course.points[next_point_5].heading++;
            if (course.points[next_point_5].heading >= 0x10) {
                course.points[next_point_5].heading = 0;
            }
            refresh_editor_positions(1);
            return;
        case 0x19:
        case 0x1a:
            if (chosen_value() == 0x19) {
                next_point_5 = editor_left_position;
            }
            else {
                next_point_5 = editor_right_position;
            }
            if (course.points[next_point_5].heading-- == 0) {
                course.points[next_point_5].heading = 0xf;
            }
            refresh_editor_positions(1);
            return;
        case 7:
            entered_9 = atoi((int)(page_text + 0x32));
            course.points[editor_left_position].speed = entered_9;
            return;
        case 8:
            entered_9 = atoi((int)(page_text + 0x64));
            course.points[editor_right_position].speed = entered_9;
            return;
        case 9:
            points_between_4 = editor_right_position - editor_left_position;
            speed_difference_5 = atoi((int)(page_text + 0x64)) - atoi((int)(page_text + 0x32));
            for (p = 0; points_between_4 >= p; p++) {
                entered_9 = atoi((int)(page_text + 0x32)) + speed_difference_5 * p / points_between_4;
                course.points[editor_left_position + p].speed = entered_9;
            }
            return;
        case 0xa:
        case 0xb:
            if (chosen_value() == 0xa) {
                next_point_5 = editor_left_position;
            }
            else {
                next_point_5 = editor_right_position;
            }
            course.points[next_point_5].is_visible = 1 - course.points[next_point_5].is_visible;
            refresh_editor_positions(1);
            return;
        case 0xc:
            for (next_point_5 = 0; course.pit_point_count > next_point_5; next_point_5++) {
                course.pit_points[next_point_5].heading <<= 1;
            }
            for (next_point_5 = 0; course.point_count > next_point_5; next_point_5++) {
                course.points[next_point_5].heading <<= 1;
            }
            return;
        case 0xe:
            editor_right_position = course.point_count;
            refresh_editor_positions(1);
            draw_editor_course(1);
            return;
        case 0xf:
        case 0x10:
            if (chosen_value() == 0xf) {
                entered_9 = course.points[editor_left_position].heading;
            }
            else {
                entered_9 = course.points[editor_right_position].heading;
            }
            for (next_point_5 = editor_left_position; next_point_5 <= editor_right_position; next_point_5++) {
                course.points[next_point_5].heading = entered_9;
            }
            refresh_editor_positions(1);
            return;
        case 0x11:
        case 0x12:
            if (chosen_value() == 0x11) {
                entered_9 = course.points[editor_left_position].is_visible;
            }
            else {
                entered_9 = course.points[editor_right_position].is_visible;
            }
            for (next_point_5 = editor_left_position; next_point_5 <= editor_right_position; next_point_5++) {
                course.points[next_point_5].is_visible = entered_9;
            }
            refresh_editor_positions(1);
            return;
        case 0x1e:
            pit_course_from_picture();
            return;
        }
    }
}
