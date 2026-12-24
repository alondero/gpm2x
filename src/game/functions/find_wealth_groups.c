/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bbf50.

#include "sponsor.h"

extern unsigned int sponsor_order[];
int sort_sponsors(void);

void find_wealth_groups(void)
{
    int i;
    int the_wealth;
    int count;

    count = 0;
    sort_sponsors();
    the_wealth = 0;
    wealth_groups[count].first = the_wealth;
    for (i = 0; i < 0x1a; i = i + 1) {
        if (sponsors[sponsor_order[i]].wealth != the_wealth) {
            wealth_groups[count].last = i - 1;
            count = count + 1;
            wealth_groups[count].first = i;
            the_wealth = the_wealth + 1;
        }
    }
    wealth_groups[4].last = 0x1a;
}
