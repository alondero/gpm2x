/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cbca0.

#include "team.h"

extern short invented_name_number;
extern char invented_names;
extern char staff_kind;
int next_invented_name(void);
int invent_replacement(void);
int rand();
int strcpy();

void invent_department_head(int team, int role)
{
    struct contract *pointer;

    staff_kind = (unsigned char)role;
    invent_replacement();
    pointer = &teams[team].contracts[role - 4];
    pointer->person = 0x20;
    pointer->races = 1;
    pointer->salary = 25000;
    pointer->race_bonus = 500;
    pointer->championship_bonus = 5000;
    pointer->age = ((rand() * 10) / 0x7fff) +
        ((rand() * 10) / 0x7fff) + 0x14;
    pointer->ability = (char)((rand() * 5) / 0x7fff);
    next_invented_name();
    strcpy(pointer->name, &invented_names + (int)(short)invented_name_number * 0x14);
}
