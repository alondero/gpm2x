/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475ec0.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern short player_team;
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int restore_area(int x, int y, int width, int height);

void draw_research_bar(int line, int role, int flags)
{
    unsigned int y;
    int x;
    x = 0x82;

    y = role * 0x14 + 0x82;
    restore_area(x, y, 100, 0x10);
    restore_area(x + 0xa0, y, 0x28, 0x10);
    draw_bar(x, y, 100, 0x10,
        (int)teams[player_team].line_share[role].line[line],
        100, 0);
    if ((flags & 2) != 0) {
        refresh_area(x, y, x + 0xc8, y + 0x10);
    }
}
