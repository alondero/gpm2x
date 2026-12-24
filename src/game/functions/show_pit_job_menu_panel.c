/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005168e0.

#include "text.h"

extern int pit_stop_choice;
extern int panel_y;
extern char text_buffer[];
extern int panel_x;
extern int main_window;
extern int app_instance;
extern int panel_flags;
void open_panel();
void add_panel_control();
void add_panel_hotspot();
void show_panel();
void store_window();
int draw_pit_job_menu_panel();
int pit_job_menu_panel_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_pit_job_menu_panel(int mode)
{
    int the_value;

    the_value = 0;
    pit_stop_choice = mode;
    open_panel("", 0xa0, 0x70, 0, (int)draw_pit_job_menu_panel, (int)pit_job_menu_panel_action);
    panel_flags |= 0x20;
    panel_y = mode * 0x16 + 0xca;
    panel_x = 0x9c;
    add_panel_control(0, load_text(0x11de), 0x57, 0x3d, 2, 0x63, 1, 0, 0);
    for (; the_value < 4; the_value++) {
        add_panel_hotspot(the_value, 8, the_value * 0x10 + 5, 0x8c, 0x10);
    }
    show_panel(0);
    store_window(0, main_window);
}
