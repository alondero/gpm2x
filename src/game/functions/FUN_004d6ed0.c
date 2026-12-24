/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6ed0.

extern int saved_screen;
extern int framebuffer;
extern int clear_screen();
extern int show_area();
extern int wait_for_network();
extern int abs();
extern double acos();
extern double asin();
extern double cos();
extern double sin();
extern double sqrt();

void FUN_004d6ed0(void)
{
    double root_p;
    double the_step;
    double this_step_number;
    double angle;
    int picture_offset;
    double unread_n;
    int unread_4;
    double x;
    double new_x;
    double down_9;
    double new_y_2;
    int unread;
    char *the_screen;
    int the_target;
    double the_dx;
    double middle_y_6;
    double the_middle_x;
    double y;

    the_screen = (char *)framebuffer;
    return;
    the_middle_x = 320.0;
    middle_y_6 = 220.0;
    the_step = 57.2957823142244;
    unread_4 = -0x6c5622db;
    unread = 0x3f91df46;
    this_step_number = 0.0;
    for (; this_step_number < 10.0; this_step_number = this_step_number + 1.0) {
        clear_screen(0xa);
        picture_offset = 0;
        y = 0.0;
        for (; y < 400.0; y = y + 1.0) {
            x = 0.0;
            for (; x < 640.0; x = x + 1.0) {
                the_dx = (double)abs((int)(x - the_middle_x));
                down_9 = (double)abs((int)(y - middle_y_6));
                root_p = the_dx * the_dx + down_9 * down_9;
                root_p = sqrt(root_p);
                angle = asin(down_9 / root_p);
                unread_n = acos(the_dx / root_p);
                angle = this_step_number * the_step + angle;
                down_9 = sin(angle) * root_p;
                the_dx = cos(angle) * root_p;
                new_x = the_dx + the_middle_x;
                new_y_2 = down_9 + middle_y_6;
                if (new_x < 0.0 || new_y_2 < 0.0 || new_x > 640.0 || new_y_2 > 400.0) {
                }
                else {
                    the_target = (int)new_y_2 * 0x280;
                    the_target += (int)new_x;
                    the_screen[the_target] = *(char *)(picture_offset + saved_screen);
                }
                picture_offset++;
            }
        }
        show_area(0, 0, 0x280, 0x1cc);
        wait_for_network(0xa);
    }
}

