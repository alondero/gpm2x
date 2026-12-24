/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern int active_control;
void free_track_pictures();
void free_race_cars();
void show_main_page();

void post_test_report_page_action()
{
    if (active_control != 0) {
        free_track_pictures();
        free_race_cars();
        show_main_page();
    }
}
