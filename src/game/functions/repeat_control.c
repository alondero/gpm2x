/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004506e0.

extern int page_handler;
extern int panel_handler;
extern char ui_mode;
extern int panel_control;
extern int message_box_state;
extern int active_control;
int panel_control_under_mouse();
int control_under_mouse();
int release_control();

void repeat_control(void)
{
    if (message_box_state == 1) {
        release_control();
    }
    else {
        switch ((int)ui_mode) {
        case 11:
            if (control_under_mouse() == active_control) {
                ((void (*)(void))page_handler)();
            }
            break;
        case 10:
            if (panel_control_under_mouse() == panel_control) {
                ((void (*)(void))panel_handler)();
            }
            break;
        }
    }
}
