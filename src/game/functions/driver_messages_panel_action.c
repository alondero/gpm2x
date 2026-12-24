/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00512230.

int close_panel();
int resume_race_clock();
int enable_race_menus();
int show_race_windows();

void driver_messages_panel_action()
{
    close_panel(0);
    show_race_windows();
    resume_race_clock();
    enable_race_menus();
}
