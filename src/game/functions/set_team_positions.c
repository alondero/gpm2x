/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e9b20.

#include "driver.h"
#include "team.h"

void set_team_positions(void)
{
    int other_team;
    int the_position;
    unsigned int points [78];
    int highest;
    int position;

    for (other_team = 0; other_team < 0xd; other_team = other_team + 1) {
        points[other_team] = (unsigned int)teams[other_team].points;
    }
    the_position = 0;
    while (the_position < 0xd) {
        highest = 0;
        for (other_team = 0; other_team < 0xd; other_team = other_team + 1) {
            if ((int)highest < (int)points[other_team]) {
                highest = points[other_team];
            }
        }
        position = the_position;
        for (other_team = 0; other_team < 0xd; other_team = other_team + 1) {
            if (points[other_team] == highest) {
                teams[other_team].position = (unsigned char)the_position;
                points[other_team] = 0xffffffff;
                position = position + 1;
            }
        }
        the_position = position;
    }
    for (other_team = 0; other_team < 0x4e; other_team = other_team + 1) {
        points[other_team] = (unsigned int)drivers[other_team].season_points;
    }
    the_position = 0;
    while (the_position < 0x4e) {
        highest = 0;
        for (other_team = 0; other_team < 0x4e; other_team = other_team + 1) {
            if ((int)highest < (int)points[other_team]) {
                highest = points[other_team];
            }
        }
        position = the_position;
        for (other_team = 0; other_team < 0x4e; other_team = other_team + 1) {
            if (points[other_team] == highest) {
                drivers[other_team].position = (unsigned char)the_position;
                points[other_team] = 0xffffffff;
                position = position + 1;
            }
        }
        the_position = position;
    }
}
