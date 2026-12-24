/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cfe70.

#include "event.h"

extern unsigned char event_index;
extern short player_team;
extern unsigned int panel_control;
int close_panel(unsigned char flags);
int move_driver_to_team(int team, int driver, unsigned char seat);
int hire_assistant(unsigned int role, int person);
int next_event(void);
int contract_expired_panel_action(void);

void vacancy_panel_action(void)
{
    if (panel_control == 0) {
        close_panel(4);
        if (events[(unsigned int)event_index].kind == 17) {
            move_driver_to_team((int)player_team, events[(unsigned int)event_index].values[0],
                events[(unsigned int)event_index].values[1]);
        }
        else {
            hire_assistant(events[(unsigned int)event_index].kind - 9, (int)player_team);
        }
        next_event();
    }
    else {
        contract_expired_panel_action();
    }
}
