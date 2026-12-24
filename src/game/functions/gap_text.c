/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00522ac0.

#include "text.h"
#include "car.h"
#include "lap.h"

extern char text_buffer[];
extern int app_instance;
struct lap_time gap_between_cars(int car, int other_car);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern int sprintf();
extern int strchr();
extern int strcpy();

int gap_text(int car, int other_car, char *text, int flags)
{
    int this_result;
    int lap_3;
    struct lap_time gap;

    this_result = 0;
    gap = gap_between_cars(car, other_car);
    if (gap.lap == -1) {
        lap_3 = cars[car].lap - cars[other_car].lap;
        if (lap_3 != 0) {
            sprintf(text, load_text(0x12e0), abs(lap_3));
        }
        else {
            strcpy(text, load_text(0x2672));
        }
    }
    else {
        if ((flags & 1) != 0) {
            if (gap.is_clean != 0 && other_car != car) {
                strcpy(text, "+");
            }
            else {
                if (gap.is_clean == 0) {
                    strcpy(text, "-");
                }
            }
        }
        else {
            *text = 0;
        }
        sprintf(strchr(text, 0), "%.2d:%.2d.%.3d", gap.minutes, gap.seconds, gap.fraction);
        this_result = 1;
    }
    return this_result;
}
