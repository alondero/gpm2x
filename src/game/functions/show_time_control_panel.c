/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00447e90.

#include "text.h"

extern char draw_time_control_panel[];
extern char time_control_panel_action[];
extern char text_buffer[];
extern int app_instance;
extern int panel_flags;
extern char time_control_minutes;
extern char time_limit_minutes;
extern int open_panel();
extern int add_panel_hotspot();
extern int show_panel();
extern int start_time_limit();
extern int stop_time_limit();
extern int add_customise_buttons();
extern int disable_control();
extern int add_panel_text_field();
extern int count_human_teams();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int show_time_control_panel(void)
{
    char this_text[20];

    return 0;
    stop_time_limit();
    if (count_human_teams() == 1) {
        start_time_limit();
        return 0;
    }
    open_panel(load_text(0x127a), 0x1a4, 0xa8, 0, (int)draw_time_control_panel, (int)time_control_panel_action);
    panel_flags |= 0x20;
    add_customise_buttons(1);
    add_panel_hotspot(0, 0x14, 0x46, 0x78, 0x14);
    add_panel_hotspot(0, 0x14, 0x5f, 0x78, 0x14);
    sprintf((int)this_text, "%d", time_control_minutes);
    add_panel_text_field(0x8c, 0x46, 0xb4, 0x58, 0, 2, (int)this_text, 0);
    add_panel_hotspot(0, 0xe6, 0x46, 0x78, 0x14);
    add_panel_hotspot(0, 0xe6, 0x5f, 0x78, 0x14);
    sprintf((int)this_text, "%d", time_limit_minutes);
    add_panel_text_field(0x159, 0x46, 0x181, 0x58, 0, 2, (int)this_text, 0);
    if (time_control_minutes == 0) {
        disable_control(3);
    }
    if (time_limit_minutes == 0) {
        disable_control(6);
    }
    show_panel(0);
    return 1;
}
