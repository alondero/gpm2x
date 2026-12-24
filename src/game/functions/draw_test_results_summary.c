/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fb310.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "team.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
unsigned char * driver_name(int driver);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();
int strcpy();

void draw_test_results_summary(int redraw)
{
    int row_8;
    struct test_run *run;
    int the_box_x;
    int time_x_2;
    char this_text[200];
    int c;
    int right_x_8;
    int left_x_2;

    c = 0xbc;
    left_x_2 = 0x2e;
    right_x_8 = 0x50;
    time_x_2 = 0xff;
    the_box_x = 0x12c;
    text_colour = 100;
    draw_text(load_text(0x2722), left_x_2, c, 0);
    c = c + 0x14;
    text_colour = 0xdc;
    draw_text(load_text(0x272d), left_x_2, c, 0);
    draw_text(load_text(0x272e), right_x_8, c, 0);
    draw_text(load_text(0x2730), time_x_2, c, 0);
    c = c + 0x12;
    text_colour = 0xb;
    for (row_8 = 0; row_8 < teams[player_team].test_count; row_8 = row_8 + 1) {
        run = teams[player_team].tests + row_8;
        draw_number(row_8 + 1, left_x_2, c, 0);
        draw_text(driver_name(run->driver), right_x_8, c, 0);
        if ((*(unsigned short *)&run->was_completed == 0) || (run->time.minutes == 9999)) {
            strcpy(this_text, load_text(0x272b));
        }
        else {
            sprintf(this_text, "%d:%.2d:%.3d", run->time.minutes,
                run->time.seconds, run->time.fraction);
        }
        draw_text(this_text, time_x_2, c, 0);
        c = c + 0xf;
    }
    if (redraw != 0) {
        show_area(0x2d, 0xb4, 300, 0xfa);
    }
}
