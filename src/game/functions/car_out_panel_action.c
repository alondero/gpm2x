/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00527fb0.

extern int car_out_shown;
extern char ui_mode;
void close_panel();
void resume_race_clock();
void show_tv_report_panel();
int tv_events_waiting();
void enable_race_menus();
void show_race_windows();
void show_car_out_panel();
void clear_cars_out();
int cars_out_waiting();

void car_out_panel_action()
{
    car_out_shown++;
    if (cars_out_waiting() <= car_out_shown) {
        if (ui_mode == 0xa) {
            close_panel(0);
        }
        clear_cars_out();
        if (tv_events_waiting() != 0) {
            show_tv_report_panel();
        } else {
            show_race_windows();
            enable_race_menus();
            resume_race_clock();
        }
    } else {
        close_panel(4);
        show_car_out_panel();
    }
}
