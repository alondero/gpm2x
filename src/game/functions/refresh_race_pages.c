/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050abc0.

#include "network_state.h"

extern int page_draw;
int draw_race_page();
void start_waiting_cursor();
int stop_waiting_cursor();
int draw_two_cars_page();

void refresh_race_pages()
{
    if (network.mode != 0) {
        if (network.player == 0) {
            return;
        }
        if (page_draw == (int)draw_two_cars_page || page_draw == (int)draw_race_page) {
            start_waiting_cursor();
        } else {
            stop_waiting_cursor();
        }
    }
}
