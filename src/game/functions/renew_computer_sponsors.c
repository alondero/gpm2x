/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bbd30.

#include "rules.h"
#include "sponsor.h"
#include "team.h"

extern short race_index;
extern short player_team;
extern short current_year;
int find_wealth_groups(void);
int sponsor_group_for_team(int team, int *first, int *count);
int rand();

void renew_computer_sponsors(void)
{
    int this_vals[7];
    int the_choice;

    this_vals[6] = 0xc;
    this_vals[5] = 0;
    this_vals[0] = 3;
    this_vals[1] = 4;
    this_vals[2] = 5;
    this_vals[3] = 0x14;
    this_vals[4] = 0x15;
    if ((current_year == 0x7cc) && (race_index < 3)) {
    }
    else {
        find_wealth_groups();
        for (player_team = 0; player_team < 0xd; player_team++) {
            if (teams[player_team].control == 0) {
                sponsor_group_for_team((int)player_team, this_vals + 5, this_vals + 6);
                the_choice = this_vals[(rand() * 5) / 0x7fff];
                if (teams[player_team].sponsor[the_choice] == 0xff) {
                    teams[player_team].sponsor[the_choice] =
                        (char)(wealth_groups[this_vals[5]].first +
                        ((rand() * this_vals[6]) / 0x7fff));
                    teams[player_team].sponsor_value[the_choice] = 0;
                    teams[player_team].sponsor_races_left[the_choice] =
                        (unsigned char)(rules.races_in_season - race_index) + 1;
                    teams[player_team].sponsor_races[the_choice] =
                        (unsigned char)(rules.races_in_season - race_index) + 1;
                    teams[player_team].sponsor_is_one_off[the_choice] = 0;
                }
            }
        }
    }
}
