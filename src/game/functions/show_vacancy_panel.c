/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cf8e0.

#include "text.h"
#include "event.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern char draw_vacancy_panel[];
extern char vacancy_panel_action[];
extern unsigned char event_index;
extern char text_buffer[];
extern short player_team;
extern int app_instance;
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int find_driver();
extern int next_event();
extern int show_contract_expired_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_vacancy_panel(void)
{
    int seat_index;

    switch (events[event_index].kind) {
    case 0xd:
        if (designers[find_designer(player_team)].contract_left == 1 && teams[player_team].contracts[0].person != 0x20) {
            show_contract_expired_panel();
        }
        return;
    case 0xe:
        if (engineers[find_engineer(player_team)].contract_left == 1 && teams[player_team].contracts[1].person != 0x20) {
            show_contract_expired_panel();
        }
        return;
    case 0xf:
        if (mechanics[find_mechanic(player_team)].contract_left == 1 && teams[player_team].contracts[2].person != 0x20) {
            show_contract_expired_panel();
        }
        return;
    case 0x10:
        if (commercial_managers[find_commercial_manager(player_team)].contract_left == 1 && teams[player_team].contracts[3].person != 0x20) {
            show_contract_expired_panel();
        }
        return;
    case 0x11:
        seat_index = events[event_index].values[1];
        if (drivers[find_driver(player_team, seat_index) - 1].contract_races_left == 0) {
            open_panel(load_text(0x1b6c), 0x1e0, 0x100, 0, (int)draw_vacancy_panel, (int)vacancy_panel_action);
            add_panel_buttons(0x10);
            show_panel(0);
        }
        else {
            next_event();
        }
        return;
    }
}
