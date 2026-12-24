/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005120e0.

int close_panel();
int resume_race_clock();
int refresh_race_pages();
int enable_race_menus();
int show_race_windows();

void weather_report_panel_action()
{
    close_panel(0);
    show_race_windows();
    resume_race_clock();
    enable_race_menus();
    refresh_race_pages();
}
