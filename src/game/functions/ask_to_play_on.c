/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cf1e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "text.h"
#include "team.h"

extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
int reset_game_data(void);
int show_career_options_page(void);
int move_players_first(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int announce_next_race(void);
int count_human_teams(void);
int finish_career(void);
int find_ended_team(void);
unsigned int leave_network_game(void);

void ask_to_play_on(void)
{
    int the_index;

    if (network.mode != 0) {
        for (the_index = 0; the_index < 4; the_index = the_index + 1) {
            teams[the_index].control = 0;
        }
        page_choice_3 = 0;
        leave_network_game();
    }
    teams[page_choice_2].control = 0;
    if (page_choice_3 == 0x16) {
        if (show_message(main_window, load_text(7000), load_title(0x1b59), 4) == 6) {
            teams[page_choice_2].scenario = 0;
            teams[page_choice_2].control = 1;
        }
    }
    if (count_human_teams() == 0) {
        reset_game_data();
        show_career_options_page();
    }
    else {
        page_choice_2 = find_ended_team();
        if (page_choice_2 != -1) {
            finish_career();
        }
        else {
            move_players_first();
            announce_next_race();
        }
    }
}
