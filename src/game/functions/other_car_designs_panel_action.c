/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045efe0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "team.h"

extern int main_window;
extern int app_instance;
extern char text_buffer[];
extern int panel_control;
extern short player_team;
extern int page_draw;
extern int page_choice_1;
extern char title_buffer[];
extern int kept_choice;
int close_panel(unsigned char flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page_busy(unsigned int flags);
int shade_control(int control, int redraw);
int enable_control(int control, int redraw);
int load_external_part_pictures(void);
int load_internal_part_pictures(void);
int draw_internals_page(void);
int draw_externals_page(void);
int draw_other_car_designs_row(int row, int redraw);

void other_car_designs_panel_action(void)
{
    int this_previous;

    switch (panel_control) {
    case 1:
        page_choice_1 = kept_choice;
        close_panel(0);
        break;
    case 0:
        if (teams[panel_controls[page_choice_1 + 2].value].control == 2) {
            show_message(main_window, load_text(0x8ac), load_title(0x1ac5), 0);
        }
        else {
            page_choice_1 = panel_controls[page_choice_1 + 2].value;
            close_panel(0);
            if (kept_choice != page_choice_1) {
                if (page_draw == draw_internals_page) {
                    load_internal_part_pictures();
                    if (player_team == page_choice_1) {
                        enable_control(0x15, 0);
                        enable_control(0x14, 0);
                    }
                    else {
                        shade_control(0x14, 0);
                        shade_control(0x15, 0);
                    }
                }
                else if (page_draw == draw_externals_page) {
                    load_external_part_pictures();
                    if (player_team == page_choice_1) {
                        enable_control(0x13, 0);
                        enable_control(0x18, 0);
                    }
                    else {
                        shade_control(0x13, 0);
                        shade_control(0x18, 0);
                    }
                }
                show_page_busy(0);
            }
        }
        break;
    default:
        if (panel_control - 2 != page_choice_1) {
            this_previous = page_choice_1;
            page_choice_1 = 0xffffffff;
            draw_other_car_designs_row(this_previous, 1);
            page_choice_1 = panel_control - 2;
            draw_other_car_designs_row(page_choice_1, 1);
        }
        break;
    }
}
