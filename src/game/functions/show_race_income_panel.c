/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047a9f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern char text_buffer[];
extern short player_team;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int draw_race_income_panel(void);
int race_income_panel_action(void);
int merchandise_income(int team);
int sponsorship_income(int team);

void show_race_income_panel(void)
{

    open_panel(load_text(0x1892), 0x1c4, 0x13a, 0, draw_race_income_panel, race_income_panel_action);
    add_panel_buttons(1);
    if ((merchandise_income((int)player_team) != 0) || (sponsorship_income((int)player_team) != 0)) {
        add_panel_control(0, load_text(0x1893), 0, 0, 2, 0x67, 1, 0, 0x5000);
    }
    show_panel(0);
}
