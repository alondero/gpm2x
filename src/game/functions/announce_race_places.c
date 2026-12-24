/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004abdd0.

#include "car.h"
#include "driver.h"

extern int next_commentary_place;
extern char places_commentary_step;
extern int last_announced_car;
extern int wanted_music;
int car_in_place(int place);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
int rand();

void announce_race_places(int car)
{
    int the_car;

    if ((wanted_music == 0) && ((rand() * 7) / 0x7fff == 0)) {
        if (next_commentary_place < car) {
            the_car = car_in_place(next_commentary_place);
            if (last_announced_car == the_car) {
                last_announced_car = -1;
                next_commentary_place = car;
                places_commentary_step = 2;
            }
            else {
                last_announced_car = the_car;
                play_commentary(0x48, 0, 4, next_commentary_place,
                    (int)drivers[cars[the_car].driver].id, 0, 0);
                next_commentary_place = next_commentary_place + 1;
            }
        }
        else {
            next_commentary_place = car;
            places_commentary_step = 2;
        }
    }
}
