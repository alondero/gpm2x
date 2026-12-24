/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00419450.

#include "driver.h"
#include "team.h"

int swap_driver_records(int driver, int other_driver);
int find_driver(unsigned int team, unsigned int seat);
int memcpy();
int rand();

void move_driver_to_team(unsigned char team, int driver, unsigned char seat)
{
    int free_driver;
    int weakest_team;
    int loop;
    int driver_number_index;
    int second_driver;
    int value_2;

    loop = 0;
    do {
        free_driver = (rand() * 0x1e) / 0x7fff + 0x1e;
    } while (drivers[free_driver].team <= 0xd);
    if (0x4e <= driver) {
    high_scan_loop:
        driver = driver - 1;
        if (driver >= 0) {
            if (drivers[driver].team != 0xe) goto high_scan_loop;
        }
    high_scan_done:
        ;
    }
    else {
        if (drivers[driver].team == 0xe) goto low_done;
    low_candidate:
        if (driver != 0x4e) {
            value_2 = 0x7fff;
            for (loop = 0; loop < 0xd; loop = loop + 1) {
                if ((teams[loop].control == 0) &&
                    (drivers[find_driver(loop, 0) - 1].season_points <
                    (unsigned short)value_2)) {
                    value_2 = drivers[find_driver(loop, 0) - 1].season_points;
                    weakest_team = loop;
                }
            }
            second_driver = find_driver(weakest_team, 1);
            drivers[second_driver - 1].seat = 2;
            driver_number_index = find_driver(weakest_team, 0);
            drivers[driver_number_index - 1].seat = 1;
            value_2 = find_driver(weakest_team, 2) - 1;
            if (0 <= value_2) {
                memcpy(&drivers[value_2], &drivers[driver], 0xae);
                drivers[value_2].team = (unsigned char)weakest_team;
                drivers[value_2].seat = 0;
            }
        }
    low_done:
        ;
    }
    swap_driver_records(free_driver + 0x1e, driver);
    if (drivers[driver].team != 14) {
        drivers[driver].team = team;
        drivers[driver].seat = seat;
    }
    drivers[driver].absence_races = 0;
    drivers[driver].latest_position = 0xff;
    teams[(unsigned int)drivers[driver].team].driver_talks[driver] = 0;
}
