/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00451200.

#include "network_state.h"

extern short page_context;
extern int circuit_choice_from_setup;
extern unsigned char season_number;
extern short player_team;
extern int ready_to_race();
extern int open_personnel_page();
extern int open_car_page();
extern int open_finance_page();
extern int open_research_page();
extern int open_sponsor_page();
extern int start_race();
extern int start_link_race();
extern int order_computer_drivers();
extern int open_office_page();
extern int show_all_news();
extern int open_results_page();
extern int open_contract_page();
extern int open_choose_circuit_page();

void icon_bar_choice(int icon)
{
    icon--;
    switch (icon) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        open_car_page(icon);
        return;
    case 7:
    case 8:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
        open_personnel_page(icon - 7);
        return;
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
        open_results_page(icon - 0xd);
        return;
    case 0x13:
    case 0x14:
    case 0x15:
        open_research_page(icon - 0x13);
        return;
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
        open_sponsor_page(icon - 0x16);
        return;
    case 0x1a:
        show_all_news(0);
        return;
    case 0x1b:
        circuit_choice_from_setup = 0;
        if (ready_to_race(player_team, 3) != 0) {
            open_choose_circuit_page();
        }
        return;
    case 0x1c:
    case 0x1d:
    case 0x1e:
        page_context = 0;
        open_finance_page(icon - 0x1c);
        return;
    case 0x1f:
        if (season_number > 0) {
            order_computer_drivers();
        }
        if (network.mode != 0) {
            if (ready_to_race(player_team, 1) != 0) {
                start_link_race(player_team);
            }
            return;
        }
        if (ready_to_race(-1, 1) != 0) {
            start_race();
        }
        return;
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
        if (season_number > 0) {
            order_computer_drivers();
        }
        open_office_page(icon - 0x20);
        return;
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
        page_context = 0;
        open_contract_page(icon - 0x24);
        return;
    }
}
