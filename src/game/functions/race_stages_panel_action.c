/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040dda0.

#include "network_state.h"
#include "race_action.h"
#include "settings.h"

extern int close_panel();
extern int draw_panel_control();
extern unsigned char session_type;
extern int toggle_control();
extern int panel_control;
extern int enable_race_menus();
extern int show_race_windows();
extern int send_race_action();

void race_stages_panel_action(void)
{
    switch (panel_control) {
    case 0:
        if (network.mode != 0 && network.player == 0) {
            send_race_action(1, 0, ACTION_STAGES, settings.stages_to_play, session_type);
        }
        close_panel(0);
        enable_race_menus();
        show_race_windows();
        return;
    default:
        if ((settings.stages_to_play >> panel_control - 1 & 1) != 0) {
            settings.stages_to_play = settings.stages_to_play & ~(1 << panel_control - 1);
        }
        else {
            settings.stages_to_play = settings.stages_to_play | 1 << panel_control - 1;
        }
        toggle_control(panel_control, 2);
        draw_panel_control(panel_control, 0);
        return;
    }
}
