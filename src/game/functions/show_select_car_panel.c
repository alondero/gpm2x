/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052b560.

#include "text.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern unsigned char text_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control_count;
int draw_select_car_panel();
int select_car_panel_action();
void open_panel();
void add_panel_buttons();
void add_panel_hotspot();
void show_panel();
void store_window();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void show_select_car_panel(void)
{
    int race_driver_n;
    int count_7;
    int p;

    count_7 = 0;
    page_choice_2 = page_choice_1;
    open_panel(load_text(0x277b), 0x1e2, 0x170, 0, (int)draw_select_car_panel, (int)select_car_panel_action);
    add_panel_buttons(2);
    for (p = 0; p < 0x1a; p++) {
        race_driver_n = teams[p >> 1].race_driver[p & 1];
        if (race_driver_n >= 0) {
            if (race_driver_n == page_choice_1) {
                page_choice_2 = panel_control_count;
            }
            add_panel_hotspot(race_driver_n, (count_7 < 0xd ? 0x23 : 0xf0) - 0xa, (count_7 >= 0xd ? (count_7 - 0xd) * 16 : count_7 * 16) + 0x24, 0xc8, 0x10);
            count_7++;
        }
    }
    show_panel(0);
    store_window(0, main_window);
}
