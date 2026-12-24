/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00453760.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern short page_context;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern int main_window;
extern int app_instance;
extern int panel_control;
int close_panel(unsigned char flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int show_next_engine_panel(void);
int draw_engine_row(unsigned int engine, int redraw);
int change_engine(int team, int engine);
int next_event(void);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
int send_staff_change();

void engine_terms_panel_action(void)
{
    int the_saved;

    switch (panel_control) {
    case 1:
        close_panel(4);
        show_next_engine_panel();
        break;
    case 0:
        close_panel(0);
        send_mail((int)player_team, 0, 0xe, 6, page_subject, 0xffffffff);
        show_message(main_window, load_text(0x2227), load_title(0x2221), 0);
        if (page_context == 10) {
            change_engine((int)player_team, page_subject);
            next_event();
            send_staff_change((int)player_team, 5, page_subject);
        }
        else {
            teams[player_team].engine_races_left = (unsigned char)page_subject;
            page_choice_2 = (int)player_team;
            page_subject = (unsigned int)teams[player_team].engine;
            show_page(0);
            send_staff_change((int)player_team, 9, teams[player_team].engine_races_left);
        }
        break;
    default:
        the_saved = page_subject;
        page_subject = panel_control - 2;
        draw_engine_row(the_saved, 1);
        draw_engine_row(page_subject, 1);
        break;
    }
}
