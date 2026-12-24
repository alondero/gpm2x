/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cf3d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "event.h"
#include "driver.h"

extern unsigned char event_index;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int show_panel(unsigned char flags);
int find_driver(unsigned int team, unsigned int seat);
int next_event(void);
int draw_contract_expired_panel(void);
int contract_expired_panel_action(void);

void show_contract_expired_panel(void)
{
    int driver_index;

    driver_index = find_driver((int)player_team, events[(unsigned int)event_index].values[1]) - 1;
    if ((events[(unsigned int)event_index].kind == 17) &&
        ((driver_index < 0 || ((int)drivers[driver_index].contract_races_left > 0)))) {
        next_event();
    }
    else {
        open_panel(load_text(0x1b6c), 0x1e0, 0x100, 0, draw_contract_expired_panel, contract_expired_panel_action);
        add_panel_buttons(1);
        show_panel(0);
    }
}
