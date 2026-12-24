/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00518c80.

#include "text.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
void show_choose_circuit_page();
void show_message();
void play_music();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void open_choose_circuit_page()
{

    if (teams[player_team].tests_today >= 2) {
        show_message(main_window, load_text(0x1d9e), load_title(0x1d9c), 0);
    } else {
        play_music(3, 0);
        page_context = 7;
        page_choice_1 = player_team;
        show_choose_circuit_page();
    }
}
