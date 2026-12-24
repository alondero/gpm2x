/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004499a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int difficulty_panel_kind;
extern int page_choice_1;
extern int panel_y;
extern char text_buffer[];
extern int panel_x;
extern int app_instance;
extern int panel_flags;
extern short game_difficulty;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int key);
int show_panel(unsigned char flags);
int draw_difficulty_panel(void);
int difficulty_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_difficulty_panel(unsigned int kind)
{

    int value_2;

    difficulty_panel_kind = kind;
    page_choice_1 = (int)game_difficulty;
    open_panel(load_text(0x3b0f), 0x118, 0x140, 0, draw_difficulty_panel, difficulty_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0x22;
    panel_y = 0x53;
    add_customise_buttons(2);
    for (value_2 = 0; value_2 < 5; value_2 = value_2 + 1) {
        add_panel_hotspot_key(value_2, 0, value_2 * 0x20 + 0x1e, 0xc0, 0x1c, value_2 + 0x31);
    }
    add_panel_hotspot_key(10, 0, 0, 1, 1, 0x4009);
    show_panel(0);
}
