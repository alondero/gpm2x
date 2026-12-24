/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cccf0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int main_window;
int sprintf();

void check_driver_seats(void)
{
    char the_text [200];
    int the_driver;
    int driver_index;

    for (driver_index = 0; driver_index < 0x4e; driver_index = driver_index + 1) {
        for (the_driver = 0; the_driver < 0x4e; the_driver = the_driver + 1) {
            if (((drivers[the_driver].team == drivers[driver_index].team) &&
                (drivers[the_driver].seat == drivers[driver_index].seat)) &&
                (the_driver != driver_index)) {
                sprintf(the_text, "drivers %d and %d point to the same team/drno", the_driver, driver_index);
                MessageBoxA(main_window, the_text, "ERROR", 0);
            }
        }
    }
}
