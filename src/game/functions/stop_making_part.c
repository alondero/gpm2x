/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004641b0.

#include "text.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void stop_making_part(int team, int component)
{

    if (component >= 0x13) {
        if (teams[team].line_share[0].line[component - 0x13] != 0 || teams[team].line_share[1].line[component - 0x13] != 0 || teams[team].line_share[2].line[component - 0x13] != 0) {
            teams[team].line_share[0].line[component - 0x13] = 0;
            teams[team].line_share[1].line[component - 0x13] = 0;
            teams[team].line_share[2].line[component - 0x13] = 0;
            teams[team].line_done[component - 0x13].design = 0;
            teams[team].line_done[component - 0x13].engineering = 0;
            teams[team].line_done[component - 0x13].mechanics = 0;
            show_message(main_window, load_text(0x2412), load_title(0x12d), 0);
        }
    }
    else {
        if (teams[team].part_allocation[component] != 0) {
            teams[team].part_stage[component] = 0;
            teams[team].part_progress[component] = 0;
            teams[team].part_allocation[component] = 0;
            show_message(main_window, load_text(0x2412), load_title(0x12d), 0);
        }
    }
}
