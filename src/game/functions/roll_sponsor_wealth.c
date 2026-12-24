/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00431200.

#include "sponsor.h"

extern int rand();

void roll_sponsor_wealth(void)
{
    int group_sizes[5] = {6, 5, 4, 5, 6};
    int wealth_class;
    int roll;
    int roll_3;
    int n;

    for (n = 0; n < 0x1a; n++) {
        do {
            wealth_class = rand() * 5 / 0x7fff;
        } while (group_sizes[wealth_class] == 0);
        group_sizes[wealth_class]--;
        roll = rand() * 3 / 0x7fff - 1;
        roll_3 = rand() * 3 / 0x7fff - 1;
        switch (wealth_class) {
        case 0:
            sponsors[n].unread_0a = roll + 5;
            sponsors[n].unread_0c = roll_3 + 0xd;
            break;
        case 1:
            sponsors[n].unread_0a = roll + 3;
            sponsors[n].unread_0c = roll_3 + 0xb;
            break;
        case 2:
            sponsors[n].unread_0a = roll + 7;
            sponsors[n].unread_0c = roll_3 + 7;
            break;
        case 3:
            sponsors[n].unread_0a = roll + 0xa;
            sponsors[n].unread_0c = roll_3 + 5;
            break;
        default:
            sponsors[n].unread_0a = roll + 0xd;
            sponsors[n].unread_0c = roll_3 + 2;
            wealth_class = 4;
            break;
        }
        sponsors[n].wealth = wealth_class;
    }
}
