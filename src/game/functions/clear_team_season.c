/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00430cf0.

#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern unsigned char part_count[];
int reset_sponsors(void);
int work_out_insurance(unsigned int team);
unsigned char * newest_part(int team, int component);
int memset();

void clear_team_season(void)
{
    int team;
    int component;

    for (team = 0; team < 0xe; team = team + 1) {
        teams[team].enquiries = 0;
        teams[team].offences = 0;
        teams[team].sponsor_count = 0;
        for (component = 0; component < 0x13; component = component + 1) {
            teams[team].part_allocation[component] = 0;
            teams[team].part_facility_hired[component] = 0;
            if (teams[team].part_stage[component] == teams[team].part_stages_needed[component]) {
                if (part_count[component] - 1 == newest_part(team, component)) {
                }
                else {
                    teams[team].part_stage[component] = 0;
                }
            }
        }
        work_out_insurance(team);
        teams[team].season_wins = 0;
        teams[team].season_seconds = 0;
        teams[team].season_thirds = 0;
    }
    reset_sponsors();
    for (team = 0; team < 0x4e; team = team + 1) {
        memset(drivers[team].result, -1, 0x11);
    }
}
