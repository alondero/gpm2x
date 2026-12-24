/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00516750.

#include "car.h"

int team_car(int, int);
int compare_unsigned(unsigned int *, unsigned int *);
void qsort(void *base, int count, int size, int (*compare)());

struct session_order_entry {
    int score;
    unsigned char value;
    unsigned char unused;
};

void sort_pit_laps(int team)
{
    int outer;
    int the_stop_index;
    int the_car_index;
    struct session_order_entry entries[4];

    for (outer = 0; outer < 2; outer++) {
        the_car_index = team_car(outer, team);
        for (the_stop_index = 0; the_stop_index < 4; the_stop_index++) {
            entries[the_stop_index].value = the_stop_index;
            entries[the_stop_index].score = cars[the_car_index].pit_lap[the_stop_index];
        }
        qsort(entries, 4, 6, compare_unsigned);
        for (the_stop_index = 0; the_stop_index < 4; the_stop_index++) {
            if (the_stop_index < 3 && entries[the_stop_index + 1].score == entries[the_stop_index].score &&
                entries[the_stop_index + 1].score != 0xff) {
                entries[the_stop_index + 1].score++;
            } else if (entries[the_stop_index].score == 0) {
                entries[the_stop_index].score = 0xff;
            }
        }
        qsort(entries, 4, 6, compare_unsigned);
        for (the_stop_index = 0; the_stop_index < 4; the_stop_index++) {
            cars[the_car_index].pit_lap[the_stop_index] = entries[the_stop_index].score;
        }
    }
}
