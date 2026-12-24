/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040d6a0.

#include "team.h"

extern char team_names;
extern char team_logo;
extern short player_team;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_team_name_and_logo(int flags)
{
    fill_area(0x14, 0x19d, 200, 0x24, 0xb);
    draw_aligned_text(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x19, 0x1a4,
        10, 200, 0);
    draw_picture(0, 0x14, 0x181, 0x20, 0x20, &team_logo);
    if ((flags & 4) == 0) {
        show_area(0x14, 0x1a4, 200, 0x24);
        show_area(0x14, 0x181, 0x20, 0x20);
    }
}
