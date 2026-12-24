/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005166c0.

extern short race_team;
extern short focus_car;
extern short two_cars_view_on;
extern char session_started;
extern short race_seat;
extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
int team_car();
void load_race_pictures();
void load_car_speeds();
void open_two_cars_page();
void open_race_page();
void resume_race_clock();

void enter_race()
{
    focus_car = team_car(page_choice_2, page_choice_1);
    race_seat = page_choice_2;
    race_team = page_choice_1;
    control_pictures = page_button_pictures;
    load_race_pictures();
    load_car_speeds();
    if (two_cars_view_on != 0) {
        open_two_cars_page();
    } else {
        open_race_page();
    }
    if (session_started != 0) {
        resume_race_clock();
    }
}
