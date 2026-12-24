/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043cf50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern int panel_x;
extern int app_instance;
extern int panel_flags;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int draw_page_background(char background);
int draw_customise_game_panel(void);
int customise_game_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_customise_game_panel(void)
{

    draw_page_background(99);
    open_panel(load_text(0x116c), 0x1e0, 0x120, 8, draw_customise_game_panel, customise_game_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(1);
    add_panel_control(3, load_text(0x254c), 0, 0x3c, 6, 0x72, 2, 0, 0x400);
    add_panel_control(3, load_text(0x254d), 0, 0x61, 6, 0x72, 3, 0, 0x400);
    add_panel_control(3, load_text(0x116e), 0, 0x3c, 6, 100, 7, 0, 0x800);
    add_panel_control(3, load_text(0x116f), 0, 0x61, 6, 0x65, 7, 0, 0x800);
    add_panel_control(3, load_text(0x1170), 0, 0x86, 6, 0x6d, 7, 0, 0x800);
    add_panel_control(3, load_text(0x1171), 0, 0xab, 6, 99, 1, 0, 0x800);
    add_panel_control(3, load_text(0x1172), 0, 0x86, 6, 0x6d, 0xc, 0, 0x400);
    add_panel_control(3, load_text(0x1173), 0, 0xab, 6, 0x69, 3, 0, 0x400);
    add_panel_control(3, load_text(0x3b09), 0x20, 0, 4, 0x6c, 1, 0, 0x4000);
    add_panel_control(3, load_text(0x3b0a), 0xb2, 0, 4, 0x73, 1, 0, 0x4000);
    add_panel_control(3, load_text(0x3b0b), 0x140, 0, 4, 0x73, 5, 0, 0x4000);
    add_panel_control(3, load_text(0x1177), 0, 0xd0, 6, 0x74, 1, 0, 0x400);
    add_panel_control(3, load_text(0x3af1), 0, 0xd0, 6, 0x74, 10, 0, 0x800);
    show_panel(0);
}
