/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050bfa0.

#include "staff.h"
#include "driver.h"

extern short player_team;
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_driver(unsigned int team, unsigned int seat);
int rand();

void raise_morale_after_test(void)
{
    int person;
    int this_designer;

    if ((rand() * 2) / 0x7fff == 0) {
        this_designer = find_designer((int)player_team);
        if (designers[this_designer].morale < 4) {
            designers[this_designer].morale++;
        }
        person = find_mechanic((int)player_team);
        if (mechanics[person].morale < 4) {
            mechanics[person].morale++;
        }
        person = find_engineer((int)player_team);
        if (engineers[person].morale < 4) {
            engineers[person].morale++;
        }
        person = find_driver((int)player_team, 0) - 1;
        if (drivers[person].morale < 4) {
            drivers[person].morale++;
        }
        person = find_driver((int)player_team, 1) - 1;
        if (drivers[person].morale < 4) {
            drivers[person].morale++;
        }
        person = find_driver((int)player_team, 2) - 1;
        if ((person >= 0) && (drivers[person].morale < 4)) {
            drivers[person].morale++;
        }
    }
}
