/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d1c00.

#include "track.h"
#include "chassis.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
int find_driver(unsigned int team, unsigned int seat);
unsigned int ideal_suspension(unsigned int suspension, int quickness, int corner);

void set_ideal_suspension(int team, int seat)
{
    int quickness;
    int the_index;
    int loop;

    the_index = find_driver(team, seat);
    if (the_index-- != 0) {
        quickness = drivers[the_index].quickness;
        for (loop = 0; loop < 4; loop = loop + 1) {
            chassis[team][seat].suspension[loop] =
                ideal_suspension(current_track.suspension, quickness, loop);
        }
    }
}
