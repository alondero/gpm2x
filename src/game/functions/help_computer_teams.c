/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d1750.

#include "team.h"

extern short race_index;
extern unsigned char part_count[];
extern int fitted_part();
extern int newest_part();
extern int memset();
extern int rand();

void help_computer_teams(void)
{
    char buffer_2[76];
    int the_team;
    char this_buffer[36];
    int the_component;
    int part_index;

    switch (race_index) {
    case 2:
    case 6:
    case 0xa:
    case 0xf:
        break;
    default:
        return;
    }
    memset((int)this_buffer, 0, 0x24);
    memset((int)buffer_2, 0, 0x4c);
    for (the_team = 0; the_team < 0xd; the_team++) {
        if (teams[the_team].control == 1) {
            for (the_component = 0; the_component < 9; the_component++) {
                if (teams[the_team].line_progress[the_component] > *(int *)(this_buffer + the_component * 4)) {
                    *(int *)(this_buffer + the_component * 4) = teams[the_team].line_progress[the_component];
                }
            }
            for (the_component = 0; the_component < 0x13; the_component++) {
                part_index = newest_part(the_team, the_component);
                if (teams[the_team].part_owned[the_component][part_index] != part_index) {
                    *(int *)(buffer_2 + the_component * 4) = part_index;
                }
            }
        }
    }
    for (the_team = 0; the_team < 0xd; the_team++) {
        if (teams[the_team].control == 0) {
            for (the_component = 0; the_component < 9; the_component++) {
                if (teams[the_team].line_progress[the_component] <= 0x5a && (teams[the_team].line_progress[the_component] + 0x14 < *(int *)(this_buffer + the_component * 4) || (teams[the_team].line_progress[the_component] >= 0x50 && *(int *)(this_buffer + the_component * 4) >= 0x50))) {
                    teams[the_team].line_progress[the_component] = teams[the_team].line_progress[the_component] + 0xa;
                }
            }
            if (rand() * 3 / 0x7fff + 3 > teams[the_team].quality) {
                for (the_component = 0; the_component < 0x13; the_component++) {
                    if (*(int *)(buffer_2 + the_component * 4) != 0) {
                        part_index = newest_part(the_team, the_component);
                        if (teams[the_team].part_owned[the_component][part_index] == part_index) {
                            teams[the_team].part_owned[the_component][part_index + 1] = part_count[the_component] - 1;
                            fitted_part(the_team, 0, the_component, teams[the_team].part_owned[the_component][part_index + 1], 1);
                            fitted_part(the_team, 1, the_component, teams[the_team].part_owned[the_component][part_index + 1], 1);
                            fitted_part(the_team, 2, the_component, teams[the_team].part_owned[the_component][part_index + 1], 1);
                        }
                    }
                }
            }
        }
    }
}
