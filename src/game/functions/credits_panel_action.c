/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00410f50.

int close_panel();
int enable_race_menus();
int show_race_windows();

void credits_panel_action()
{
    close_panel(0);
    enable_race_menus();
    show_race_windows();
}
