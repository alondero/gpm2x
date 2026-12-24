/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00426e40.

#include "staff.h"

int promote_assistant(int role, int person);

void hire_assistant(unsigned int role, int person)
{
    switch(role) {
    case 4:
        designers[person].assistants[0]++;
        break;
    case 5:
        engineers[person].assistants[0]++;
        break;
    case 6:
        mechanics[person].assistants[0]++;
        break;
    case 7:
        commercial_managers[person].assistants[0]++;
        break;
    }
    promote_assistant(role, person);
    return;
}
