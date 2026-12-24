/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eca40.

#include "team.h"

extern unsigned char rolled_teams[];
extern unsigned char teams_by_points;
extern unsigned int page_choice_1;
unsigned int compare_unsigned(unsigned int *param_1, unsigned int *param_2);
int qsort();

void sort_teams_by_points(void)
{
    unsigned char table_7[80];
    int unused_2;
    int the_team;
    int unread_8;

    unread_8 = 0;
    page_choice_1 = 0;
    for (the_team = 0; the_team < 0xd; the_team = the_team + 1) {
        if (teams[the_team].control != 2) {
            table_7[page_choice_1 * 6 + 4] = (unsigned char)the_team;
            *(unsigned int *)(table_7 + page_choice_1 * 6) =
                0xffffff - (unsigned int)teams[the_team].points;
            page_choice_1 = page_choice_1 + 1;
        }
    }
    qsort(table_7, page_choice_1, 6, compare_unsigned);
    for (the_team = 0; the_team < ((int)page_choice_1); the_team = the_team + 1) {
        *(unsigned char **)(&teams_by_points + the_team * 4) =
            &teams[(unsigned int)table_7[the_team * 6 + 4]];
        rolled_teams[the_team] = table_7[the_team * 6 + 4];
    }
}
