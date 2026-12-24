/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051fad0.

#include "testing.h"
#include "team.h"

extern short test_track;
extern unsigned char player_team;
int rand();
void pick_test_teams(void);

void pick_test_teams(void)
{
    int team;
    int count;

    team = 0;
    count = 0;
    for (; team < 0xd && count < 4; team++) {
        if (teams[team].home_circuit == test_track || ((rand() << 2) / 0x7fff) == 0) {
            if (teams[team].control == 0) {
                test_results[count].team = team;
                test_results[count].driver = 0;
                test_results[count].minutes = 0x270f;
                test_results[count].seconds = 0x270f;
                test_results[count].fraction = 0x270f;
                test_results[count].programme = 0;
                count++;
            }
        }
    }
    if (count < 4) {
        pick_test_teams();
    }
    test_results[0].team = player_team;
}
