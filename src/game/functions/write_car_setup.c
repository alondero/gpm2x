/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b2080.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "chassis.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;

int write_car_setup(HFILE file)
{
    if (_lwrite(file, &chassis[page_choice_1][page_choice_2], sizeof(struct chassis)) == -1) {
        return 0;
    }
    return 1;
}
