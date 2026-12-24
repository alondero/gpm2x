/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049daa0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "car.h"
#include "team.h"

extern short race_team;
extern char team_names;
extern char text_buffer[];
extern int app_instance;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
unsigned char * driver_name(int driver);
int fill_area(int x, int y, int width, int height, int colour);
int redraw_whole_window(void);
int sprintf();
int strcpy();

void draw_team_times(void)
{
    int the_loop;
    int i;
    int car_a;
    char the_text[100];
    int the_dead;

    the_dead = (int)race_team;
    i = 0x20;
    for (the_loop = 0; the_loop < 3; the_loop = the_loop + 1) {
        car_a = (int)teams[race_team].race_driver[the_loop];
        if (car_a >= 0) {
            i = i + 0xf;
            fill_area(0x1e, i, 0x104, 0xf, 0xb);
            draw_text(driver_name((int)cars[car_a].driver), 0x2e, i, 0);
            draw_text(&team_names +
                (unsigned int)teams[cars[car_a].team].name * 0x14, 0x9f,
                i, 0);
            if (cars[car_a].qualifying_minutes == 9999) {
                strcpy(the_text, load_text(0x2672));
                draw_text("--", 0x21, i, 0);
            }
            else {
                draw_number(cars[car_a].grid_slot + 1, 0x21, i, 0);
                sprintf(the_text, "%.2d:%.2d.%.3d",
                    (int)cars[car_a].qualifying_minutes,
                    (int)cars[car_a].qualifying_seconds,
                    (int)cars[car_a].qualifying_fraction);
            }
            draw_text(the_text, 0xd8, i, 0);
        }
    }
    redraw_whole_window();
}
