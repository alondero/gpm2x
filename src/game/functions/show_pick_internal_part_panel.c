/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00456290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "team.h"

extern unsigned int kept_choice;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_pick_internal_part_panel(void);
int pick_internal_part_panel_action(void);
unsigned int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);

void show_pick_internal_part_panel(int component)
{
    int part = 0;
    int this_keys[16] = {
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x71, 0x77, 0x65, 0x72, 0x74, 0x79, 0x75, 0x69
    };

    page_choice_3 = component;
    open_panel(load_text(0x1a0e), 0x140, 0x180, 0, draw_pick_internal_part_panel, pick_internal_part_panel_action);
    panel_y = panel_y - 8;
    add_panel_control(0, load_text(0x12f0), 0, 0x156, 2, 0x6f, 1, 0, 0x100);
    add_panel_control(0, load_text(0x12f1), 0, 0x156, 2, 99, 1, 0, 0x1000);
    add_panel_control(0, load_text(0x1a0f), 0, 0x156, 2, 0x73, 1, 0, 0x2000);
    for (; part < 0x10; part = part + 1) {
        if (teams[player_team].part_owned[page_choice_3][part] != 16) {
            add_panel_hotspot(teams[player_team].part_owned[page_choice_3][part], 0x12,
                part * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = this_keys[part];
        }
    }
    kept_choice = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    show_panel(0);
}
