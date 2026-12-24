/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005181a0.

#include "network_state.h"
#include "window.h"

extern char tv_report;
extern int pit_stops_expected;
int draw_race_page();
int choose_tv_event();
void tv_report_panel_action();

void show_next_tv_report()
{
    if (network.mode != 0 && (windows[0].page_draw != (int)draw_race_page || pit_stops_expected != 0)) {
    } else {
        if (choose_tv_event() == 0) {
            tv_report = 1;
            tv_report_panel_action();
        }
    }
}
