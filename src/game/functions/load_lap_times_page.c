/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052aa10.

extern short focus_car;
extern unsigned char race_page_open;
extern int page_choice_1;
extern int common_button_pictures;
extern int control_pictures;
extern int page_button_pictures;
void stop_waiting_cursor();
void lower_windows_count();
void load_backdrop();
void show_lap_times_page();

void load_lap_times_page()
{
    stop_waiting_cursor();
    lower_windows_count();
    race_page_open = 0;
    page_choice_1 = focus_car;
    control_pictures = page_button_pictures;
    control_pictures = common_button_pictures;
    load_backdrop("dumgame.pcx", 4);
    show_lap_times_page(focus_car);
}
