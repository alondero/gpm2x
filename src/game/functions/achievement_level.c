/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004108b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

#define ZEXT14(x) ((unsigned int)(unsigned char)(x))

extern unsigned char season_number;
int points_in_season(int team, int season);

unsigned int achievement_level(int team)
{
    int points_won;
    int season;
    unsigned int achievement_step_2;
    int points_for_level [46];

    season = 0;
    points_for_level[0] = 1;
    points_for_level[1] = 2;
    points_for_level[2] = 4;
    points_for_level[3] = 8;
    points_for_level[4] = 10;
    points_for_level[5] = 0xf;
    points_for_level[6] = 0x14;
    points_for_level[7] = 0x1e;
    points_for_level[8] = 0x28;
    points_for_level[9] = 0x32;
    points_for_level[10] = 0x46;
    points_for_level[0xb] = 100;
    points_for_level[0xc] = 0x7d;
    points_for_level[0xd] = 0xaa;
    points_for_level[0xe] = 200;
    points_for_level[0xf] = 0xfa;
    points_for_level[0x10] = 300;
    points_for_level[0x11] = 400;
    points_for_level[0x12] = 500;
    points_for_level[0x13] = 0x28a;
    points_for_level[0x14] = 900;
    points_for_level[0x15] = 0x4e2;
    points_for_level[0x16] = 0x5dc;
    points_for_level[0x17] = 0x6d6;
    points_for_level[0x18] = 2000;
    points_for_level[0x19] = 0x8ca;
    points_for_level[0x1a] = 0x9c4;
    points_for_level[0x1b] = 0xabe;
    points_for_level[0x1c] = 3000;
    points_for_level[0x1d] = 0xcb2;
    points_for_level[0x1e] = 0xdac;
    points_for_level[0x1f] = 0xea6;
    points_for_level[0x20] = 4000;
    points_for_level[0x21] = 0x1194;
    points_for_level[0x22] = 5000;
    points_for_level[0x23] = 6000;
    points_for_level[0x24] = 7000;
    points_for_level[0x25] = 8000;
    points_for_level[0x26] = 9000;
    points_for_level[0x27] = 10000;
    points_for_level[0x28] = 12000;
    points_for_level[0x29] = 14000;
    points_for_level[0x2a] = 16000;
    points_for_level[0x2b] = 18000;
    points_for_level[0x2c] = 20000;
    points_for_level[0x2d] = 25000;
    for (points_won = 0; season <= (int)(unsigned int)season_number; season = 1 + season) {
        points_won = points_won + points_in_season(team, season);
    }
    achievement_step_2 = (unsigned int)teams[team].achievement_step;
    while (points_for_level[achievement_step_2] < points_won) {
        achievement_step_2 = achievement_step_2 + 1;
        if (achievement_step_2 >= 0x2e) break;
    }
    if ((int)(unsigned int)teams[team].achievement_step < (int)achievement_step_2) {
        teams[team].achievement_step = (unsigned char)achievement_step_2;
        teams[team].achievement_level++;

        if (9 <= teams[team].achievement_level) {
            teams[team].achievement_level = 9;
        }
    }
    return ZEXT14(teams[team].achievement_level);
}
