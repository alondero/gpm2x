/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042a010.

#include "team.h"

extern short player_team;
extern char staff_kind;
extern int test_letter;
int show_letter_page(void);
int strcpy();

void show_test_letter(void)
{
    strcpy((char *)(((char *)&teams[player_team]) + 0x3c6), "Malcolm Dugdale");
    teams[player_team].contracts[0].ability = 0;
    staff_kind = 4;
    test_letter = 0;
    show_letter_page();
}
