/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00473e40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int icon_bar_action(void);
int leave_finance_pages();
int show_loan_amount_panel(int choice);
int largest_loan(void);

void bank_loans_page_action(void)
{

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        leave_finance_pages();
        break;
    case 2:
        if (teams[player_team].loan_remaining != 0) {
            show_loan_amount_panel(0);
        }
        else {
            show_message(main_window, load_text(0x3acc), load_title(0x17ca), 0);
        }
        break;
    case 3:
        if (largest_loan() < 1) {
            if (teams[player_team].loan > 0) {
                show_message(main_window, load_text(0x2397), load_title(0x2264), 0);
            }
            else {
                show_message(main_window, load_text(0x2396), load_title(0x2264), 0);
            }
        }
        else {
            show_loan_amount_panel(1);
        }
        break;
    default:
        icon_bar_action();
        break;
    }
}
