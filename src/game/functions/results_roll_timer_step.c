/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eb3f0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"
#include "result.h"
#include "team.h"

extern unsigned char roll_row;
extern unsigned char last_grand_prix;
extern int roll_y;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int upper_case(unsigned char *text);
int restore_screen(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
int restore_area(int x, int y, int width, int height);
char * last_name(char *name);
int strcpy();

void results_roll_timer_step(void)
{
    int the_picture;
    unsigned int name_2;
    int x_9;
    int other_team;
    int i;
    char the_text[52];
    int the_driver;

    i = roll_y;
    the_picture = (unsigned int)roll_row;
    restore_screen();
    strcpy(the_text, &last_grand_prix);
    upper_case(the_text);
    for (; i < 0x168 && the_picture < 0x1a;) {
        the_driver = (int)race_results[the_picture].driver;
        other_team = (int)race_results[the_picture].team;
        if (race_results[the_picture].team != -1) {
            name_2 = last_name(driver_name(the_driver));
            draw_picture(the_picture, 0x32, i - 3, 0x21, 0x21, scratch_buffer);
            draw_picture(teams[other_team].livery, 0x1c2 - i, i, 0x80, 0x1e, graphics_buffer);
            if (teams[other_team].control == 1) {
                draw_aligned_text(name_2, 0x82, i, 0xe0, 0, 0);
            }
            else {
                draw_aligned_text(name_2, 0x82, i, 0xdc, 0, 0);
            }
            draw_aligned_text(&team_names + (unsigned int)teams[other_team].name * 0x14, 0x186, i,
                0xe0, 0, 0);
        }
        i = i + 0x23;
        the_picture = the_picture + 1;
    }
    roll_y = roll_y - 4;
    if (roll_y < 0x28) {
        roll_y = roll_y + 0x23;
        roll_row++;

        if (roll_row == 0x1a) {
            roll_y = 0x168;
            roll_row = 0;
        }
    }
    restore_area(0x32, 0x1e, 0x244, 0x28);
    restore_area(0x32, 0x168, 0x244, 0x1a);
    if ((control_under_mouse() == 1) && (active_control == 1)) {
        draw_control(1, 0x40);
    }
    else {
        draw_control(1, 0);
    }
    x_9 = draw_aligned_text(load_text(0x7d2), 0x15, 0x1b, 10, 0, 0);
    draw_aligned_text(the_text, x_9, 0x1b, 10, 0, 0);
    x_9 = draw_aligned_text(load_text(0x7d2), 0x13, 0x19, 0xdc, 0, 0);
    draw_aligned_text(the_text, x_9, 0x19, 0xe0, 0, 0);
    show_area(0x13, 0x19, 0x24e, 0x1e);
    show_area(0x32, 0x3c, 0x24e, 300);
}
