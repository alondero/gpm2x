/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3d40.

#include "team.h"

int play_music(int tune);

void play_position_tune(int team)
{
    switch(teams[team].position) {
    case 0:
        play_music(0x20, 0);
        break;
    case 1:
        play_music(0x21, 0);
        break;
    case 2:
        play_music(0x12, 0);
        break;
    case 3:
        play_music(0x15, 0);
        break;
    case 4:
        play_music(0x17, 0);
        break;
    case 5:
        play_music(0x19, 0);
        break;
    case 6:
        play_music(0x1a, 0);
        break;
    case 7:
        play_music(0x1b, 0);
        break;
    case 8:
        play_music(0x1c, 0);
        break;
    case 9:
        play_music(0x1d, 0);
        break;
    case 10:
        play_music(0x1e, 0);
        break;
    default:
        play_music(0x11, 0);
        break;
    }
}
