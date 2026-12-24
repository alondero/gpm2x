/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051deb0.

#include "team.h"

extern short coverage_follows_focus;
extern short tv_coverage_teams[];
extern unsigned char coverage_flags[];
void add_hotspot();

void reset_tv_coverage(void)
{
    int p;
    int coverage;
    int i;

    i = 0;
    for (; i < 3; i++) {
        coverage = 0;
        add_hotspot(0, 0x52, i * 21 + 0x78, 0x258, 0x14);
        p = 0;
        for (; p < 0xd; p++) {
            if (teams[p].control == 1) {
                coverage |= 1 << p;
            }
        }
        tv_coverage_teams[i] = coverage;
    }
    i = 0;
    for (; i < 0x27; i++) {
        coverage_flags[i] = 7;
    }
    coverage_follows_focus = 1;
}
