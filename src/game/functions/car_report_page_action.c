/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00467de0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern int setup_is_for_testing;
extern short page_context;
extern unsigned char report_from_design;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int load_internals_page(void);
int show_internals_page(void);
int load_externals_page(void);
int show_externals_page(void);
int load_driver_aids_page(void);
int show_car_report_page(int value);
int load_car_setup_page(void);
int show_car_setup_page(void);
int next_test_car(void);
int next_seat_with_car(int seat);
int leave_testing();

void car_report_page_action(void)
{

    if (active_control == 0) {
        advance_game(0);
    }
    else if (page_context == 7) {
        report_from_design = chosen_value() == 4;
        switch(active_control) {
        case 1:
            if (show_message(main_window, load_text(0x3b72), load_title(0x2733), 1) == 1) {
                leave_testing();
            }
            break;
        case 2:
            next_test_car();
            break;
        case 3:
            if (chosen_value() == 4) {
                show_car_report_page(3);
            }
            else {
                show_car_report_page(4);
            }
            break;
        case 4:
            setup_is_for_testing = 0;
            page_choice_1 = (int)player_team;
            load_car_setup_page();
            break;
        case 5:
            page_choice_1 = (int)player_team;
            load_driver_aids_page();
            break;
        case 6:
            page_choice_1 = (int)player_team;
            load_externals_page();
            break;
        case 7:
            page_choice_1 = (int)player_team;
            load_internals_page();
            break;
        case 8:
            page_choice_2 = next_seat_with_car(page_choice_2);
            show_page(0);
            break;
        }
    }
    else {
        switch(chosen_value()) {
        case 3:
            show_internals_page();
            break;
        case 2:
            show_externals_page();
            break;
        case 4:
            show_car_setup_page();
            break;
        }
    }
}
