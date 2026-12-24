/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004860d0.

#include "control.h"

extern int page_choice_1;
extern short player_team;
extern int active_control;
int load_backdrop(char *name, unsigned int flags);
int load_internals_page(void);
int load_externals_page(void);
int load_driver_aids_page(void);

void open_car_page_for_player(void)
{
    load_backdrop("dumgame.pcx", 0x104);
    page_choice_1 = (int)(short)player_team;
    switch(page_controls[active_control].value) {
    case 0x20:
        load_internals_page();
        break;
    case 0x21:
        load_externals_page();
        break;
    case 0x22:
        load_driver_aids_page();
        break;
    default:
        ;
    }
}
