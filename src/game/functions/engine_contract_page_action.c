/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00452030.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern short page_context;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern int main_window;
extern int app_instance;
extern short current_year;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int icon_bar_action(void);
int show_engine_suppliers_panel(void);
int show_next_engine_panel(void);
int next_page_text_field(int first, int last);
int next_event(void);
int leave_supplier_pages();
int send_staff_change();
int sprintf();

void engine_contract_page_action(void)
{
    int flag_2;
    char this_text[200];

    flag_2 = 1;
    switch(active_control) {
    case 0xffffffff:
        next_page_text_field(5, 6);
        flag_2 = 0;
        break;
    case 0:
        if (page_context == 10) {
        }
        else {
            advance_game(0);
        }
        flag_2 = 0;
        break;
    case 1:
        show_engine_suppliers_panel();
        flag_2 = 0;
        break;
    case 2:
        if (teams[player_team].engine_races_left < 0x10) {
            sprintf(this_text, load_text(0x2220), current_year + 1);
            show_message(main_window, this_text, load_text(0x2221), 0);
            return;
        }
        show_next_engine_panel();
        flag_2 = 0;
        break;
    case 3:
        flag_2 = 0;
        if (teams[player_team].engine_seasons == 0) {
            show_message(main_window, load_text(0x92d), load_title(0x1784), 0);
            send_staff_change((int)player_team, 8, 0xe);
            teams[player_team].engine_seasons = 1;
            teams[player_team].engine = 0xe;
        }
        if (page_context == 10) {
            next_event();
        }
        else {
            leave_supplier_pages();
        }
        break;
    default:
        icon_bar_action();
        flag_2 = 0;
        break;
    }
    if (flag_2 == 1) {
        show_page(0);
    }
}
