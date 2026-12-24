/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004289f0.

extern int panel_control;
void close_panel();
void sign_contract();

void join_now_panel_action()
{
    if (panel_control == 0) {
        close_panel(4);
        sign_contract();
    } else if (panel_control == 1) {
        close_panel(0);
    }
}
