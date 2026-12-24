/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00443460.

#include "text.h"
#include "track.h"
#include "team.h"

extern int setup_is_for_testing;
extern short page_context;
extern int circuit_choice_from_setup;
extern unsigned char chosen_circuit;
extern char chosen_country;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int draw_page_background();
extern int restart_teams_panel();
extern int redraw_circuit();
extern int can_test_at_circuit();
extern int cost_of_testing();
extern int return_to_teams_panel();
extern int show_area();
extern int show_message();
extern int load_car_setup_page();
extern int book_payment();
extern int restore_area();
extern int money_text();
extern int money_text_2();
extern int start_test_session();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void choose_circuit_page_action(void)
{
    int x_a;
    int y_2;
    int this_amount;
    int chosen_circuit_j;
    char text_9[200];

    chosen_circuit_j = chosen_circuit;
    x_a = chosen_circuit_j % 5 * 0x51 + 0x21;
    y_2 = (chosen_circuit_j / 5 & 3) * 0x64 + 0x32;
    switch (active_control) {
        return;
    case 1:
        if (page_context == 0) {
            teams[page_choice_1].home_circuit = (char)chosen_circuit;
            teams[page_choice_1].home_country = chosen_country;
        }
        else {
            this_amount = cost_of_testing(player_team, chosen_circuit);
            if (teams[player_team].cash >= this_amount) {
                sprintf((int)text_9, load_text(0x1da6), (int)(tracks[chosen_circuit].name), money_text(this_amount), money_text_2(0x7d0));
                if (show_message(main_window, (int)text_9, load_title(0x1d9c), 4) == 6) {
                    book_payment(player_team, 0x15, cost_of_testing(player_team, chosen_circuit));
                    start_test_session(1, chosen_circuit);
                }
            }
            else {
                show_message(main_window, load_text(0x21e9), load_title(0x21ea), 0);
                start_test_session(0, 0);
            }
            return;
        }
    case 2:
        if (page_context == 0) {
            draw_page_background(0x63);
            if (page_choice_2 == 0) {
                restart_teams_panel();
            }
            else {
                return_to_teams_panel();
            }
        }
        else {
            if (circuit_choice_from_setup == 1) {
                page_context = 0;
                setup_is_for_testing = 0;
                load_car_setup_page();
            }
            else {
                start_test_session(0, 0);
            }
        }
        return;
    default:
        if (page_context == 7 && can_test_at_circuit(player_team, active_control - 3) == 0) {
            show_message(main_window, load_text(0x3b33), load_title(0x2404), 0);
            return;
        }
        restore_area(x_a - 4, y_2 - 4, 0x48, 0x48);
        chosen_circuit = active_control - 3;
        chosen_country = tracks[chosen_circuit].country;
        redraw_circuit(1);
        show_area(x_a - 4, y_2 - 4, 0x48, 0x48);
        return;
    case 0:
        ;
    }
}
