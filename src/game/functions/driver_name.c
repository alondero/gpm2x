/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004087b0.

#include "driver.h"

extern char driver_names[];
extern char invented_names[];

int driver_name(int driver)
{
    char name_id;

    name_id = drivers[driver].id;
    if (name_id < 0) {
        name_id = -name_id;
        name_id--;
        return (int)(invented_names + name_id * 0x14);
    }
    else {
        if (name_id > 0x4e) {
            name_id = 0xff - name_id;
            return (int)(invented_names + name_id * 0x14);
        }
        else {
            return (int)(driver_names + name_id * 0x15);
        }
    }
}
