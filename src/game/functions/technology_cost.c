/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00476d50.

#include "team.h"

struct week_work { short design; short mechanics; short engineering; short unknown_06; };
extern struct week_work work_on_line();

int technology_cost(int team, int line)
{
    int basic_costs[9] = {0x3e8, 0x3e8, 0x7d0, 0x32, 0xa, 0xc8, 0x15e, 0x64, 0x1f4};
    int the_result_a;
    short unread;
    int step_costs_2[9] = {0x1f4, 0x1f4, 0x1f4, 0xa, 5, 0x32, 0x32, 0xa, 0x19};
    short the_unread;
    struct week_work week_work;
    unsigned short price;
    short engineers_available;

    week_work = work_on_line(team, line);
    unread = week_work.design + 1;
    engineers_available = week_work.engineering + 1;
    the_unread = week_work.mechanics + 1;
    if (teams[team].line_progress[line] != 0) {
        price = teams[team].line_progress[line] / 0xa * step_costs_2[line] + basic_costs[line];
        the_result_a = price * 0x64;
    }
    else {
        the_result_a = 0x3e8;
    }
    return the_result_a;
}
