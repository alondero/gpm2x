/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004197a0.

#include "driver.h"
#include "team.h"

extern int marked_driver;
extern short player_team;
extern int memset();
extern int rand();

void pick_spare_driver(void)
{
    int the_driver;
    int unread;

    unread = 0;
    the_driver = 0x4e;
    do {
        marked_driver = rand() * 0x1e / 0x7fff + 0x1e;
    } while (drivers[marked_driver].team <= 0xd);
    drivers[the_driver] = drivers[marked_driver];
    drivers[the_driver].season_wins = 0;
    drivers[the_driver].team = 0xe;
    drivers[the_driver].season_points = 0;
    memset((int)(drivers[the_driver].result), -1, 0x11);
    drivers[the_driver].latest_points = 0;
    drivers[the_driver].latest_position = 0xff;
    drivers[the_driver].championships = 0;
    drivers[the_driver].fame = 0;
    drivers[the_driver].morale = 0;
    teams[player_team].driver_talks[the_driver] = 0;
}
