/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005274b0.

#include "text.h"
#include "popup.h"

extern char draw_car_out_panel[];
extern int car_out_shown;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
extern int resume_race_clock();
extern int activate_window();
extern int store_window();
extern int show_pit_board_panel();
extern int enable_race_menus();
extern int show_race_windows();
extern int car_out_panel_action();
extern int clear_cars_out();
extern int cars_out_waiting();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void show_car_out_panel(void)
{
    char the_title[200];

    if (cars_out_waiting() <= car_out_shown) {
        clear_cars_out();
        resume_race_clock();
    }
    else {
        if (cars_out[car_out_shown].kind == 0x1c) {
            if (show_pit_board_panel(cars_out[car_out_shown].car) == 0) {
                if (cars_out_waiting() <= car_out_shown + 1) {
                    car_out_panel_action();
                    return;
                    clear_cars_out();
                    show_race_windows();
                    enable_race_menus();
                    resume_race_clock();
                    return;
                }
                else {
                    car_out_panel_action();
                }
            }
            else {
                store_window(0, main_window);
            }
        }
        else {
            goto LAB_00527671;
            switch (cars_out[car_out_shown].kind) {
            case 0x1b:
                strcpy((int)the_title, load_text(0x2701));
                break;
            default:
                strcpy((int)the_title, load_text(0x26da));
                break;
            }
            open_panel((int)the_title, 0x140, 0x100, 0, (int)draw_car_out_panel, (int)car_out_panel_action);
            add_panel_buttons(1);
            show_panel(0);
            store_window(0, main_window);
            goto LAB_00527676;
        LAB_00527671:
            ;
            car_out_panel_action();
        }
    LAB_00527676:
        ;
        activate_window(0);
    }
}
