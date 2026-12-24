/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004498b0.

#include "driver.h"

extern char driver_name_before;
extern int page_choice_2;
extern int mouse_y;
extern int scratch_buffer;
extern int panel_control;
int close_panel(unsigned char flags);
unsigned char * driver_name(int driver);
int show_customise_game_panel(void);
int show_customise_driver_panel(void);
int find_driver(unsigned int team, unsigned int seat);
int memcpy();
int strcpy();

void customise_drivers_panel_action(void)
{
    int team;

    team = mouse_y - 0x5f >> 4;
    switch (panel_control) {
    case 0:
        close_panel(4);
        show_customise_game_panel();
        break;
    default:
        if (team < 0xd) {
            page_choice_2 = find_driver(team, panel_control - 1);
            if (page_choice_2 != 0) {
                page_choice_2--;
                memcpy(scratch_buffer, &drivers[page_choice_2], 0xae);
                strcpy(&driver_name_before, (char *)driver_name(page_choice_2));
                close_panel(4);
                show_customise_driver_panel();
            }
        }
        break;
    }
}
