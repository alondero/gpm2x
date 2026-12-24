/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00520f60.

#include "network_state.h"
#include "race_action.h"

extern short teams_to_run_count;
extern short teams_run;
extern unsigned char session_type;
void show_area();
void draw_bar();
void restore_area();
void send_race_action();

void draw_session_progress(int done, int total, int now)
{
    int the_xx;
    int x;
    int the_value;
    int y;

    the_xx = 0x86;
    x = 0x1e;
    y = 0x1ac;
    if (session_type == 2) {
        if (total != 0) {
            the_value = done * the_xx / total;
        } else {
            the_value = 0;
        }
        restore_area(x, y, 0x8d, 0x1c);
        draw_bar(x + 4, y + 5, the_xx, 0x15, the_value, the_xx, 4);
        if (now != 0) {
            show_area(x, y, 0x8d, 0x1c);
        }
        if (network.mode != 0 && network.player == 0) {
            send_race_action(0, 0, ACTION_TEAMS_RUN, teams_run, teams_to_run_count);
        }
    }
}
