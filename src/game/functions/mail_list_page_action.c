/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d75a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern unsigned short mail_count[];
extern short page_context;
extern unsigned int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char unsaved_changes;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int icon_bar_action(void);
int leave_office_pages(void);
int show_mail_list_page(void);
int show_mail_message_page(void);
int count_mail_of_kind(int team, int kind);
int next_mail_of_kind(int team, int kind, int start, int step);

void mail_list_page_action(void)
{

    switch(active_control) {
    case 0:
        if (page_context != 10) {
            advance_game(0);
        }
        break;
    case 1:
        if (show_message(main_window, load_text(0x23a3), load_title(0x9f9), 0x34) == 6) {
            unsaved_changes = 1;
            mail_count[player_team] = 0;
            show_mail_list_page();
        }
        break;
    case 2:
        leave_office_pages();
        break;
    default:
        if (chosen_value() >= 100) {
            icon_bar_action();
        }
        else {
            page_choice_1 = active_control - 2;
            page_choice_2 = count_mail_of_kind((int)player_team, page_choice_1);
            if (page_choice_2 == 0) {
                show_message(main_window, load_text(0x9f8), load_title(0x9f9), 0x30);
            }
            else {
                page_choice_3 = next_mail_of_kind((int)player_team, page_choice_1, 0xffffffff, 1);
                show_mail_message_page();
            }
        }
        break;
    }
}
