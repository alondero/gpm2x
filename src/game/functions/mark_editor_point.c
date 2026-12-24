/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00524f00.

extern int editor_left_position;
extern int editor_right_position;
extern int mouse_x;
extern int mouse_y;
int find_course_point();
void draw_editor_course();
void show_editor_speeds();

void mark_editor_point(int right_side)
{
    int clicked_point;
    int the_editor_left_position;

    clicked_point = find_course_point(mouse_x, mouse_y);
    if (clicked_point != -1) {
        if (right_side == 0) {
            editor_left_position = clicked_point;
        } else {
            editor_right_position = clicked_point;
        }
        if (editor_right_position < editor_left_position) {
            the_editor_left_position = editor_left_position;
            editor_left_position = editor_right_position;
            editor_right_position = the_editor_left_position;
        }
        draw_editor_course(1);
        show_editor_speeds();
    }
}
