/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00511670.

#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
int find_mechanic();
int compare_unsigned();
void qsort(void *base, int count, int size, int (*compare)());

struct team_order_entry {
    int score;
    unsigned char value;
    unsigned char unused;
};

void rank_mechanics(int unused, char *out)
{
    struct team_order_entry entries[39];
    int other_team;
    int index;

    for (other_team = 0; other_team < 0xd; other_team++) {
        index = find_mechanic(other_team);
        entries[other_team].value = mechanics[index].team;
        entries[other_team].score = (mechanics[index].assistants[3]) * 5 +
            mechanics[index].assistants[2] * 2 +
            mechanics[index].ability * 5 +
            mechanics[index].assistants[4] * 10 +
            mechanics[index].assistants[1];
    }
    qsort(entries, 0xd, 6, compare_unsigned);
    for (other_team = 0; other_team < 0xd; other_team++) {
        *out = entries[other_team].value;
        out++;
    }
}
