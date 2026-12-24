/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049dce0.

#include "result.h"
#include "team.h"

extern char team_names;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
unsigned char * driver_name(int driver);
int fill_area(int x, int y, int width, int height, int colour);
int redraw_whole_window(void);
int sprintf();

void draw_best_times(void)
{
    int this_max;
    char this_text[100];
    int this_loop;
    int f;

    f = 0x20;
    this_max = qualifying_times.count < 8 ? qualifying_times.count : 8;
    for (this_loop = 0; (this_loop+0) < this_max; this_loop = this_loop + 1) {
        f = f + 0xf;
        fill_area(0x1e, f, 0x104, 0xf, 0xb);
        draw_number(this_loop + 1, 0x21, f, 0);
        draw_text(driver_name((int)qualifying_times.rows[this_loop].driver), 0x2e, f, 0);
        draw_text(&team_names +
            (unsigned int)teams[qualifying_times.rows[this_loop].team].name *
            0x14, 0x9f, f, 0);
        sprintf(this_text, "%.2d:%.2d.%.3d", (int)qualifying_times.rows[this_loop].minutes,
            (int)qualifying_times.rows[this_loop].seconds,
            (int)qualifying_times.rows[this_loop].fraction);
        draw_text(this_text, 0xd8, f, 0);
    }
    redraw_whole_window();
}
