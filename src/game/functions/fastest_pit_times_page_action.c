/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern int active_control;
extern short two_cars_view_on;
void send_go_on();
void open_two_cars_page();
void return_to_race_page();

void fastest_pit_times_page_action()
{
    if (active_control == 1) {
        send_go_on();
        if (two_cars_view_on != 0) {
            open_two_cars_page();
        } else {
            return_to_race_page();
        }
    }
}
