/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a7e80.

#include "chassis.h"
#include "team.h"

extern unsigned char season_number;
int load_backdrop(char *name, unsigned int flags);
int draw_car_sponsors(unsigned int team, unsigned int seat, int all_zones);
int sprintf();

void draw_team_car(int team, int seat, int other_seat, unsigned int flags)
{
    char name [52];

    if (flags != 0) {
        flags = 0x7fff;
    }
    sprintf(name, "cars\\carovr%d.pcx", (unsigned int)teams[team].livery);
    if (other_seat == 0) {
        load_backdrop(name, 0x34);
    }
    else if (other_seat == 1) {
        load_backdrop(name, 0x35);
    }
    else if (other_seat == 2) {
        load_backdrop(name, 0x74);
    }
    if (((flags & 2) != 0) &&
        (chassis[team][seat].season_built < (short)(unsigned short)season_number)) {
        sprintf(name, "cars\\scars%d.pcx", (unsigned int)teams[team].livery);
        if (other_seat == 0) {
            load_backdrop(name, 0x34);
        }
        else if (other_seat == 1) {
            load_backdrop(name, 0x35);
        }
        else if (other_seat == 2) {
            load_backdrop(name, 0x74);
        }
    }
    if ((flags & 1) != 0) {
        draw_car_sponsors(team, other_seat, 0);
    }
}
