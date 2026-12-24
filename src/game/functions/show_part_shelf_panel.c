/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045a3c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"
#include "window.h"
#include "part.h"

extern int unused_0;
extern int unused_1;
extern unsigned int kept_choice;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern short player_team;
extern unsigned int marked_part;
extern unsigned char text_buffer[];
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_y;
extern int part_shelf_y[];
extern unsigned char * component_names[];
extern unsigned int page_choice_3;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int add_panel_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
int draw_part_shelf_panel(void);
int part_shelf_panel_action(void);

void show_part_shelf_panel(void)
{
    int scan_2;
    int part;

    part = 0;
    open_panel(component_names[page_choice_3], 0x140, 0x180, 0, draw_part_shelf_panel,
        part_shelf_panel_action);
    panel_y = panel_y - 8;
    add_panel_control(0, load_text(0x12f0), 0, 0x156, 2, 0x6f, 1, 0, 0x100);
    add_panel_control(0, load_text(0x12f1), 0, 0x156, 2, 99, 1, 0, 0x1000);
    add_panel_control(0, load_text(0x1ef3), 0, 0x156, 2, 0x6c, 1, 0, 0x2000);
    marked_part = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    for (scan_2 = 0; scan_2 < 0x10; scan_2++) {
        if (teams[page_choice_1].part_owned[page_choice_3][scan_2] == marked_part) {
            break;
        }
    }
    marked_part = scan_2;
    for (; part < 0x10; part = part + 1) {
        if ((parts[page_choice_3 * 0x10 + part].cost >= 0) &&
            (teams[player_team].part_owned[page_choice_3][part] != 16)) {
            add_panel_drag_hotspot(teams[player_team].part_owned[page_choice_3][part],
                ((part & 3) * 0x45 + 0xb6) - panel_x,
                part_shelf_y[part >> 2] - panel_y, 0x42, 0x44);
        }
        else {
        }
    }
    kept_choice = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0, 2);
    show_panel(0);
}
