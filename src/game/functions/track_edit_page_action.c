/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00524e90.

#include "control.h"

extern int page_flags;
extern char ui_mode;
extern int panel_flags;
extern int active_control;
void mark_editor_point();
void refresh_editor_positions();

void track_edit_page_action()
{

    if (active_control == 1) {
        if (flag_is_set(1) != 0) {
            mark_editor_point(0);
            refresh_editor_positions(1);
        }
    }
}
