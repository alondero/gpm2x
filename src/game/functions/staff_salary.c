/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041ddc0.

#include "staff.h"

unsigned int staff_salary(unsigned int kind, int person)
{
    switch(kind) {
    case 4:
        return designers[person].salary;
        break;
    case 5:
        return engineers[person].salary;
        break;
    case 6:
        return mechanics[person].salary;
        break;
    case 7:
        return commercial_managers[person].salary;
        break;
    }
}
