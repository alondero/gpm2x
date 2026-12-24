/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041ea80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern int page_choice_1;
extern int page_choice_2;
extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern int panel_x;
extern char staff_kind;
extern int app_instance;
extern int panel_width;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_recruitment_panel(void);
int recruitment_panel_action(void);
int find_department_head(unsigned int kind, unsigned int team);
int sprintf();

void show_recruitment_panel(void)
{
    int the_index;
    char this_text[140];

    the_index = 0;
    page_choice_1 = 0;
    page_choice_2 = find_department_head((int)staff_kind, (int)player_team);
    sprintf(this_text, load_text(0x193c));
    open_panel(this_text, 0x140, 0x1a0, 4, draw_recruitment_panel, recruitment_panel_action);
    panel_x = 0x12f;
    panel_y = 0x1e;
    add_panel_buttons(1);
    add_panel_control(0, load_text(0x12f3), 0x40, 0, 3, 0x6e, 1, 0, 0x4000);
    add_panel_control(0, load_text(0x1ef1), 0xa9, 0, 2, 0x66, 2, 0, 0x4000);
    for (; the_index < 0x10; the_index = the_index + 1) {
        add_panel_hotspot(the_index, 0x12, the_index * 0x10 + 0x37, panel_width - 0x24, 0x14);
    }
    show_panel(0);
}
