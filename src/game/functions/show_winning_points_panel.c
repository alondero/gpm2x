/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043dfa0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern short points_for_place[];
extern short points_for_fastest_lap;
extern short points_for_pole;
extern int panel_y;
extern char text_buffer[];
extern int panel_x;
extern int app_instance;
extern int scratch_buffer;
extern int panel_flags;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int show_panel(unsigned char flags);
int draw_winning_points_panel(void);
int winning_points_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int sprintf();

void show_winning_points_panel(void)
{
    int i;
    int *scratch_buffer_4;
    char the_text[12];

    scratch_buffer_4 = scratch_buffer;
    open_panel(load_text(0x1194), 0x158, 0x184, 0, draw_winning_points_panel, winning_points_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (i = 0; i < 0x16; i = i + 1) {
        *scratch_buffer_4 = points_for_place[i];
        scratch_buffer_4 = scratch_buffer_4 + 1;
    }
    for (i = 0; i < 10; i = i + 1) {
        sprintf(the_text, "%d", points_for_place[i]);
        add_panel_text_field(0x46, i * 0x12 + 0x36, 0x69, i * 0x12 + 0x46, 0, 2, the_text, 0);
    }
    for (i = 0; i < 10; i = i + 1) {
        sprintf(the_text, "%d", points_for_place[i + 10]);
        add_panel_text_field(0xe6, i * 0x12 + 0x36, 0x109, i * 0x12 + 0x46, 0, 2, the_text, 0);
    }
    sprintf(the_text, "%d", (int)points_for_fastest_lap);
    add_panel_text_field(0x46, 0x129, 0x6e, 0x139, 0, 2, the_text, 0);
    sprintf(the_text, "%d", (int)points_for_pole);
    add_panel_text_field(0x46, 0x14c, 0x6e, 0x15c, 0, 2, the_text, 0);
    show_panel(0);
}
