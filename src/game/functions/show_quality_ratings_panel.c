/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441860.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "staff.h"
#include "engine.h"

extern int chosen_value;
extern int panel_y;
extern int panel_width;
extern int page_choice_3;
extern int panel_x;
extern int app_instance;
extern unsigned char text_buffer[];
extern int page_choice_2;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int draw_quality_ratings_panel(void);
int quality_ratings_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_quality_ratings_panel(void)
{

    int value_2;

    value_2 = 0;
    switch(page_choice_2) {
    case 1:
        chosen_value = (int)designers[page_choice_3].ability;
        break;
    case 2:
        chosen_value = (int)engineers[page_choice_3].ability;
        break;
    case 3:
        chosen_value = (int)mechanics[page_choice_3].ability;
        break;
    case 4:
        chosen_value = (int)commercial_managers[page_choice_3].ability;
        break;
    case 5:
        chosen_value = (int)engines[page_choice_3].quality;
        break;
    }
    open_panel(load_text(0x1202), 0x120, 0x120, 8, draw_quality_ratings_panel, quality_ratings_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; value_2 < 10; value_2 = value_2 + 1) {
        add_panel_area(value_2, panel_x + 0x12, value_2 * 0x12 + 100,
            panel_x + panel_width - 0x12, value_2 * 0x12 + 0x76);
    }
    show_panel(0);
}
