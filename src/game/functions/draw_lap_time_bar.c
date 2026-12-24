/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a1580.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "car.h"
#include "text.h"
#include "result.h"

extern short car_count;
extern int app_instance;
extern short focus_car;
extern char text_buffer[];
extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int fill_area(int x, int y, int width, int height, int colour);
int sprintf();
int strcpy();

void draw_lap_time_bar(void)
{
    char text_9[68];

    fill_area(0x1c, 0xb8, 0x82, 0xc, 0x28);
    fill_area(0xa8, 0xb8, 0x78, 0xc, 0x28);
    text_colour = 10;
    if (!((focus_car < car_count) &&
        (cars[focus_car].lap_minutes != 9999))) {
        sprintf(text_9, load_text(0x1c05));
    }
    else {
        if (cars[focus_car].laps_since_pit < 1) {
            sprintf(text_9, load_text(0x2671));
        }
        else {
            sprintf(text_9, load_text(0x1c06), (int)last_lap_times[focus_car].time[MINUTES],
                (int)last_lap_times[focus_car].time[SECONDS],
                (int)last_lap_times[focus_car].time[FRACTION]);
        }
    }
    draw_text(text_9, 0xab, 0xb7, 0);
    if (cars[focus_car].best_minutes != 9999) {
        sprintf(text_9, load_text(0x1c07), (int)cars[focus_car].best_minutes,
            (int)cars[focus_car].best_seconds,
            (int)cars[focus_car].best_fraction);
    }
    else {
        strcpy(text_9, load_text(0x1c08));
    }
    draw_text(text_9, 0x1f, 0xb7, 0);
}
