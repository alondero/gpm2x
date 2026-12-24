/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c9230.

#include "team.h"

extern int rand();

void set_line_shares(int team, int last_position)
{
    int important_lines[9] = {3, 4, -1, -1, -1, -1, -1, -1, -1};
    int p;
    int line;

    if (last_position < 3) {
        teams[team].line_share[0].overall = 0x28;
    }
    else {
        if (last_position < 6) {
            teams[team].line_share[0].overall = 0x19;
        }
        else {
            if (last_position < 0xb) {
                teams[team].line_share[0].overall = 0xa;
            }
            else {
                teams[team].line_share[0].overall = 0;
            }
        }
    }
    teams[team].line_share[0].overall = teams[team].line_share[0].overall + rand() * 5 / 0x7fff;
    teams[team].line_share[1].overall = teams[team].line_share[0].overall;
    teams[team].line_share[2].overall = teams[team].line_share[0].overall;
    for (p = 0; teams[team].line_share[0].active_lines > p; p++) {
        line = important_lines[p];
        if (line == -1 || teams[team].line_progress[line] >= 0x32) {
            line = teams[team].line_share[0].active_lines * rand() / 0x7fff;
        }
        if (teams[team].line_progress[line] < 0x64) {
            ((short *)(&teams[team].line_share[0].line[0]))[line] = 0x64;
            ((short *)(&teams[team].line_share[1].line[0]))[line] = 0x64;
            ((short *)(&teams[team].line_share[2].line[0]))[line] = 0x64;
            break;
        }
        line = -2;
    }
    if (line == -2) {
        teams[team].line_share[2].overall = 0;
        teams[team].line_share[1].overall = teams[team].line_share[2].overall;
        teams[team].line_share[0].overall = teams[team].line_share[1].overall;
    }
}
