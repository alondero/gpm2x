/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6340.

#include "team.h"
#include "network_state.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int restore_area();
extern int draw_text();
extern int show_area();
extern char text_colour;
extern char team_names[];
extern int tag_player_it;

void draw_tag_names(int redraw)
{
    int other_team;
    int y;
    int x;

    return;
    x = 0x14;
    y = 0x190;
    restore_area(0, 0x190, 0x27e, 0x26);
    for (other_team = 0; network.players > other_team; other_team++) {
        if (network.player == other_team) {
            text_colour = 0xe0;
        }
        else {
            text_colour = 0x19;
        }
        draw_text((int)(team_names + teams[other_team].name * 0x14), x, y, 0);
        if (other_team == tag_player_it) {
            draw_text("IT!", x + 0xc8, y, 0);
        }
        y += 0x14;
        if (other_team == 1) {
            x = 0x140;
            y = 0x190;
        }
    }
    if (redraw != 0) {
        show_area(0, 0x190, 0x280, 0x28);
    }
}
