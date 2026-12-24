/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00511e20.

#include "text.h"

extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_flags;
void stop_waiting_cursor();
void stop_race_clock();
void disable_race_menus();
void hide_race_windows();
int draw_weather_report_panel();
int weather_report_panel_action();
void open_panel();
void add_panel_area();
void show_panel();
void store_window();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_weather_report_panel()
{

    stop_waiting_cursor();
    stop_race_clock();
    disable_race_menus();
    hide_race_windows();
    open_panel(load_text(0x23a7), 0x140, 0x100, 0, draw_weather_report_panel, weather_report_panel_action);
    panel_flags |= 0x20;
    add_panel_area(0, 0, 0, 0x280, 0x1cc);
    show_panel(0);
    store_window(0, main_window);
}
