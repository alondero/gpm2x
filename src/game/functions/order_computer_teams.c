/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c9d00.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort
#include "team.h"

extern int unused_0;
extern int unused_1;
int compare_second_number(int param_1, int param_2);
int qsort();

int order_computer_teams(unsigned char *teams_2)
{
    unsigned int the_team;
    unsigned int the_table [26];
    size_t count;

    for (the_team = 0, count = 0; (int)the_team < 0xd; the_team = the_team + 1) {
        if (teams[the_team].control == 0) {
            the_table[count * 2] = the_team;
            the_table[count * 2 + 1] = (unsigned int)teams[the_team].last_position;
            count = count + 1;
        }
    }
    qsort(the_table, count, 8, compare_second_number);
    for (the_team = 0; (int)the_team < (int)count; the_team = the_team + 1) {
        *teams_2 = (char)the_table[the_team * 2];
        teams_2 = teams_2 + 1;
    }
    return count - 1;
}
