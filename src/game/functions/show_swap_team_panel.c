/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441060.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "staff.h"

extern int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int chosen_value;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int draw_swap_team_panel(void);
int swap_team_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_swap_team_panel(void)
{

    int value_2;

    value_2 = 0;
    switch(page_choice_2) {
    case 1:
        chosen_value = (int)designers[page_choice_3].team;
        break;
    case 2:
        chosen_value = (int)engineers[page_choice_3].team;
        break;
    case 3:
        chosen_value = (int)mechanics[page_choice_3].team;
        break;
    case 4:
        chosen_value = (int)commercial_managers[page_choice_3].team;
        break;
    }
    open_panel(load_text(0x11f8), 0xfc, 0x168, 8, draw_swap_team_panel, swap_team_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; value_2 < 0xd; value_2 = value_2 + 1) {
        add_panel_area(value_2, panel_x + 0x14, value_2 * 0x12 + 100, panel_x + 0x96,
            value_2 * 0x12 + 0x74);
    }
    show_panel(0);
}
