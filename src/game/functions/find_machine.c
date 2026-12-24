/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535f40.

#include "network.h"

int strcmp();

int find_machine(char *text)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (strcmp(text, link_machines[i].name) == 0) {
            break;
        }
    }
    return i;
}
