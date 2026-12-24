/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e8710.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "result.h"
#include "team.h"

extern char driver_incidents[];
extern char team_names;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int sprintf();
int strcpy();

void draw_race_results_page(void)
{
    int loop_3;
    int b;
    int a;
    char text_9[100];

    loop_3 = 0;
    draw_page_background(0x22);
    text_colour = 0xb;
    sprintf(text_9, load_text(0x1b97));
    text_colour = 10;
    draw_centred_text(text_9, 0x142, 0x3f, 9);
    text_colour = 0xe0;
    draw_centred_text(text_9, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    draw_text(load_text(0x1b99), 7, 0x88, 0);
    draw_text(load_text(0x1b99), 0x145, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x8e, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x1cc, 0x88, 0);
    draw_text(load_text(0x1b9b), 0xe4, 0x88, 0);
    draw_text(load_text(0x1b9b), 0x223, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x125, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x263, 0x88, 0);
    text_colour = 0xb;
    for (; loop_3 < 0x1a; loop_3 = loop_3 + 1) {
        if ((race_results[loop_3].team != -1) &&
            (0 <= race_results[loop_3].driver)) {
            if (loop_3 >= 0xd) {
                a = 0x145;
            }
            else {
                a = 7;
            }
            b = (loop_3 >= 0xd ? (loop_3 - 0xd) * 0x10 : loop_3 * 0x10) + 0x98;
            text_colour = 0xb;
            if (teams[race_results[loop_3].team].control == 1) {
                text_colour = 0xdc;
            }
            sprintf(text_9, "%.2d.", loop_3 + 1);
            draw_text(text_9, a, b, 0);
            draw_text(driver_name((int)race_results[loop_3].driver), a + 0x16, b, 0);
            draw_text(&team_names +
                (unsigned int)teams[race_results[loop_3].team].name * 0x14,
                a + 0x87, b, 0);
            if (2 <= race_results[loop_3].time[HOURS]) {
                strcpy(text_9, "2:00:00:000");
            }
            else {
                sprintf(text_9, "%d:%.2d:%.2d.%.3d", (int)race_results[loop_3].time[HOURS],
                    (int)race_results[loop_3].time[MINUTES], (int)race_results[loop_3].time[SECONDS],
                    (int)race_results[loop_3].time[FRACTION]);
            }
            if (race_results[loop_3].laps < race_results[0].laps) {
                sprintf(text_9, load_text(0x2405), (int)race_results[0].laps - (int)race_results[loop_3].laps);
            }
            else if ((unsigned char)driver_incidents[loop_3] != 0) {
                strcpy(text_9, load_text(0x22f9));
            }
            draw_text(text_9, a + 0xdf, b, 0);
            sprintf(text_9, "%d", (int)race_results[loop_3].laps);
            draw_text(text_9, (a + 0x12e) - text_width((int)text_9, 0), b, 0);
        }
    }
}
