/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bf170.

#include "rules.h"
#include "sponsor.h"
#include "team.h"

extern short player_team;
int find_wealth_groups(void);
int sponsor_group_for_team(int team, int *first, int *count);
int rand();

void give_computer_teams_sponsors(void)
{
    int shown_place;
    int i;
    int main_places[5];
    int the_first_group;
    int count;

    count = 0xc;
    main_places[0] = 3;
    main_places[1] = 4;
    main_places[2] = 5;
    main_places[3] = 0x14;
    main_places[4] = 0x15;
    find_wealth_groups();
    for (player_team = 0; player_team < 0xd; player_team++) {
        if (teams[player_team].control == 0) {
            for (i = 0; i < 5; i = i + 1) {
                sponsor_group_for_team((int)player_team, &the_first_group, &count);
                shown_place = main_places[i];
                if (teams[player_team].sponsor[shown_place] != 0xff) {
                    teams[player_team].sponsor[shown_place] =
                        (char)(wealth_groups[the_first_group].first +
                        ((rand() * count) / 0x7fff));
                    teams[player_team].sponsor_value[shown_place] = 0;
                    teams[player_team].sponsor_races_left[shown_place] = rules.races_in_season + 1;
                    teams[player_team].sponsor_races[shown_place] = rules.races_in_season + 1;
                    teams[player_team].sponsor_is_one_off[shown_place] = 0;
                }
            }
        }
    }
}
