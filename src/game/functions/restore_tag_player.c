/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6460.

#include "popup.h"

int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void restore_tag_player(int player, int redraw)
{
    restore_area(tag_players[player].x,
        tag_players[player].y, 0x10, 0x10);
    if (redraw != 0) {
        show_area(tag_players[player].x,
            tag_players[player].y, 0x10, 0x10);
    }
}
