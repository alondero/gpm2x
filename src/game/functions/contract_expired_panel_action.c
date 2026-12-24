/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cf780.

#include "event.h"

extern unsigned char event_index;
extern int page_choice_1;
extern short player_team;
extern int page_subject;
extern unsigned char staff_kind;
int close_panel(unsigned char flags);
int load_team_drivers_page(void);
int show_recruitment_panel(void);

void contract_expired_panel_action(void)
{
    close_panel(4);
    switch(events[(unsigned int)event_index].kind) {
    case 0xd:
        staff_kind = 4;
        page_subject = events[(unsigned int)event_index].values[0];
        page_choice_1 = page_subject;
        show_recruitment_panel();
        break;
    case 0xe:
        staff_kind = 5;
        page_subject = events[(unsigned int)event_index].values[0];
        page_choice_1 = page_subject;
        show_recruitment_panel();
        break;
    case 0xf:
        staff_kind = 6;
        page_subject = events[(unsigned int)event_index].values[0];
        page_choice_1 = page_subject;
        show_recruitment_panel();
        break;
    case 0x10:
        staff_kind = 7;
        page_subject = events[(unsigned int)event_index].values[0];
        page_choice_1 = page_subject;
        show_recruitment_panel();
        break;
    case 0x11:
        page_subject = (int)player_team;
        load_team_drivers_page();
        break;
    }
}
