/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004abcf0.

#include "result.h"
#include "driver.h"

extern int unused_0;
extern int next_commentary_place;
extern int wanted_music;
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
int rand();

void announce_qualifying_places(int last_place)
{
    if ((next_commentary_place < last_place) && (wanted_music == 0)) {
        if ((rand() * 7) / 0x7fff == 0) {
            if (next_commentary_place == 0) {
                play_commentary(0x48, 0, 2, (int)drivers[qualifying_times.rows[0].driver].id, 0, 0, 0);
            }
            else {
                play_commentary(0x48, 0, 4, next_commentary_place,
                    (int)drivers[qualifying_times.rows[next_commentary_place].driver].id, 0, 0);
            }
            next_commentary_place = next_commentary_place + 1;
        }
    }
}
