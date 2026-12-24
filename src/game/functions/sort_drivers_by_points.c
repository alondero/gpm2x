/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ec420.

#include "sort.h"
#include "driver.h"

extern unsigned char drivers_by_points;
extern unsigned int page_choice_1;
unsigned int compare_unsigned(unsigned int *param_1, unsigned int *param_2);
int qsort();

void sort_drivers_by_points(void)
{
    struct sort_entry ranking[78];
    int driver_2;

    page_choice_1 = 0;
    for (driver_2 = 0; driver_2 < 0x4e; driver_2 = driver_2 + 1) {
        ranking[driver_2].item = (unsigned char)driver_2;
        ranking[driver_2].score =
            0xffffff - (unsigned int)drivers[driver_2].season_points;
        if (drivers[driver_2].season_races != 0) {
            ranking[driver_2].score =
                ranking[driver_2].score - 0x14;
            page_choice_1 = page_choice_1 + 1;
        }
    }
    qsort(ranking, 0x4e, 6, compare_unsigned);
    for (driver_2 = 0; driver_2 < 0x4e; driver_2 = driver_2 + 1) {
        *(unsigned char **)(&drivers_by_points + driver_2 * 4) =
            &drivers[(unsigned int)ranking[driver_2].item];
    }
}
