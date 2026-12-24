/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00512110.

#include "text.h"

extern char text_buffer[];
extern int main_window;
extern int app_instance;
void stop_race_clock();
void disable_race_menus();
void hide_race_windows();
int open_panel();
int add_panel_buttons();
int show_panel();
int store_window();
int draw_driver_messages_panel();
int driver_messages_panel_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_driver_messages_panel()
{

    stop_race_clock();
    disable_race_menus();
    hide_race_windows();
    open_panel(load_text(0x23a7), 0x140, 0x100, 0, draw_driver_messages_panel, driver_messages_panel_action);
    add_panel_buttons(1);
    show_panel(0);
    store_window(0, main_window);
}
