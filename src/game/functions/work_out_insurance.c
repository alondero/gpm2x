/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00474f00.

#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;

void work_out_insurance(unsigned int team)
{
    int unused_1;
    int the_factor;
    int driver;
    int the_adjusted;

    driver = 0;
    unused_1 = 0;
    teams[team].insurance_premium[0] = 0;
    teams[team].insurance_premium[1] = 0;
    teams[team].insurance_premium[2] = 0;
    for (; driver < 0x4e; driver = driver + 1) {
        if (drivers[driver].team == team) {
            the_factor = 0;
            teams[(unsigned int)drivers[driver].team].insurance_premium[(unsigned int)drivers[driver].seat] = 0;
            if ((teams[(unsigned int)drivers[driver].team].insurance_policy[(unsigned int)drivers[driver].seat] & 4) == 4) {
                the_factor = 0x1b - drivers[driver].experience * 2;
                the_adjusted = (drivers[driver].salary * the_factor) / 100 / 16;
                if (the_adjusted < 10000) {
                    the_adjusted = 10000;
                }
                teams[(unsigned int)drivers[driver].team].insurance_premium[(unsigned int)drivers[driver].seat] =
                    teams[(unsigned int)drivers[driver].team].insurance_premium[(unsigned int)drivers[driver].seat] + the_adjusted;
            }
            if ((teams[(unsigned int)drivers[driver].team].insurance_policy[(unsigned int)drivers[driver].seat] & 2) == 2) {
                the_factor = 7 - drivers[driver].experience;
                the_adjusted = (drivers[driver].salary * the_factor) / 100 / 16;
                if (the_adjusted < 5000) {
                    the_adjusted = 5000;
                }
                teams[(unsigned int)drivers[driver].team].insurance_premium[(unsigned int)drivers[driver].seat] =
                    teams[(unsigned int)drivers[driver].team].insurance_premium[(unsigned int)drivers[driver].seat] + the_adjusted;
            }
        }
    }
    teams[team].insurance_cost =
        teams[team].insurance_premium[1] + teams[team].insurance_premium[0] +
        teams[team].insurance_premium[2] + 0x3d09;
}
