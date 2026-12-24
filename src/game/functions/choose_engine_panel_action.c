/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00442000.

#include "text.h"
#include "team.h"

extern int chosen_engine;
extern int page_choice_1;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int show_panel();
extern int close_panel();
extern int draw_choose_engine_row();
extern int return_to_teams_panel();
extern int show_message();
extern int count_engine_teams();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void choose_engine_panel_action(void)
{
    int the_unread;
    int engine_index;
    int other_engine_2;

    other_engine_2 = teams[page_choice_1].engine;
    switch (panel_control) {
    case 0:
        if (count_engine_teams(chosen_engine) >= 5 && other_engine_2 != chosen_engine) {
            if (show_message(main_window, load_text(0x1216), load_title(0x1217), 0x34) == 6) {
                chosen_engine = teams[page_choice_1].engine;
                show_panel(0);
                return;
            }
        }
        else {
            the_unread = -1;
            if (other_engine_2 != chosen_engine) {
                teams[page_choice_1].engine = (char)chosen_engine;
            }
        }
    case 1:
        close_panel(4);
        return_to_teams_panel();
        return;
    default:
        engine_index = chosen_engine;
        chosen_engine = panel_control - 2;
        if (engine_index != chosen_engine) {
            draw_choose_engine_row(engine_index, 1);
            draw_choose_engine_row(chosen_engine, 1);
        }
        return;
    }
}
