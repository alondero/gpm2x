/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043d810.

#include "text.h"
#include "control.h"
#include "team.h"

extern int panel_x;
extern int page_choice_1;
extern int panel_y;
extern int chosen_value;
extern int app_instance;
extern char text_buffer[];
extern int panel_flags;
extern int panel_control_count;
void load_backdrop(char *, int);
void open_panel(int, int, int, int, int, int);
void draw_team_logo_panel(void);
void team_logo_panel_action(void);
void add_customise_buttons(int);
void add_panel_area(int, int, int, int, int);
void show_panel(int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_team_logo_panel(void)
{
    int x;
    int h;

    x = panel_x + 0x19;
    h = panel_y + 0x37;
    load_backdrop("custom.pcx", 0x14);
    chosen_value = teams[page_choice_1].logo;
    open_panel(load_text(0x118a), 0x160, 0x140, 8, (int)draw_team_logo_panel, (int)team_logo_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags |= 0x20;
    add_customise_buttons(2);
    x = panel_x + 0x19;
    h = panel_y + 0x37;

    add_panel_area(1, x, h, x + 0x130, h + 0x26);
    add_panel_area(1, x, h + 0x26, x + 0x130, h + 0x4c);
    add_panel_area(1, x, h + 0x4c, x + 0x130, h + 0x72);
    add_panel_area(1, x, h + 0x72, x + 0x130, h + 0x98);
    add_panel_area(1, x, h + 0x98, x + 0x130, h + 0xbe);

    add_panel_area(1, x, h, x + 0x130, h + 0x26);
    panel_controls[panel_control_count - 1].key = 0x4025;
    add_panel_area(1, x, h + 0x26, x + 0x130, h + 0x4c);
    panel_controls[panel_control_count - 1].key = 0x4027;
    add_panel_area(1, x, h + 0x4c, x + 0x130, h + 0x72);
    panel_controls[panel_control_count - 1].key = 0x4026;
    add_panel_area(1, x, h + 0x72, x + 0x130, h + 0x98);
    panel_controls[panel_control_count - 1].key = 0x4028;
    show_panel(0);
}
