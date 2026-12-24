/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005270f0.

#include "rules.h"
#include "track.h"

extern int setup_is_for_testing;
extern short page_context;
extern int circuit_choice_from_setup;
extern short race_index;
void show_main_page();
void load_icon_bar();
void load_car_setup_page();

void return_from_testing()
{
    int unread;

    current_track = tracks[rules.season_tracks[race_index]];
    load_icon_bar();
    unread = 1;
    goto dispatch;
body:
    if (circuit_choice_from_setup == 0) {
        show_main_page();
    } else {
        page_context = 0;
        setup_is_for_testing = 0;
        load_car_setup_page();
    }
    goto end;
dead:
    goto end;
dispatch:
    goto body;
end:
    ;
}
