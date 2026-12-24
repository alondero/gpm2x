/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e46f0.

#include "team.h"

extern unsigned int page_choice_1;
extern unsigned int active_control;
int advance_game(char key);
int show_page(unsigned int flags);
int icon_bar_action(void);
int leave_office_pages(void);

void personnel_summary_page_action(void)
{

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        leave_office_pages();
        break;
    case 2:
        do {
            page_choice_1 = page_choice_1 + 1;
            if (page_choice_1 == 0xd) {
                page_choice_1 = 0;
            }
        } while (teams[page_choice_1].control == 2);
        show_page(0);
        break;
    case 3:
        do {
            if (page_choice_1-- == 0) {
                page_choice_1 = 0xc;
            }
        } while (teams[page_choice_1].control == 2);
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
