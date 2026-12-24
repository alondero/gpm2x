/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c2ff0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"
#include "team.h"

typedef struct {
    short first;
    unsigned short second;
    unsigned short third;
    unsigned short fourth;
} F432_ROW;

extern unsigned char season_number;
unsigned int set_points_in_season(int team, int season, unsigned int points);
int find_driver(unsigned int team, unsigned int seat);

void keep_season_history(int team)
{
    int the_result;
    int the_counter;

    the_counter = 0;
    set_points_in_season(team, season_number, teams[team].points);
    teams[team].history[(unsigned int)season_number].position =
        (unsigned short)teams[team].position;
    for (; the_counter < 3; the_counter = the_counter + 1) {
        the_result = find_driver(team, the_counter) - 1;
        if (the_result == -1) {
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[the_counter].first = 0xff;
        }
        else {
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[the_counter].first =
                (short)drivers[the_result].id;
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[the_counter].second =
                (unsigned short)drivers[the_result].position;
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[the_counter].third =
                drivers[the_result].season_points;
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[the_counter].fourth =
                (unsigned short)drivers[the_result].season_wins;
        }
    }
}
