/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045f690.

#include "network_state.h"
#include "text.h"
#include "message_type.h"

extern int app_instance;
extern char text_buffer[];
extern char unsaved_changes;
extern char draw_externals_page[];
extern short player_team;
extern int page_choice_1;
extern int page_draw;
extern short page_context;
extern char draw_internals_page[];
extern int panel_control;
extern char title_buffer[];
extern int main_window;
extern int page_choice_2;
extern int close_panel();
extern int draw_team_bar();
extern int show_message();
extern int draw_car_name_button();
extern int draw_mechanics_bar();
extern int copy_car_plans();
extern int send_car_setup();
extern int reload_part_pictures();
extern int save_or_load();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void copy_plans_panel_action(void)
{
    int count_9;
    int control_a;
    int count_7;
    int flag_3;
    int this_plan;
    int this_team;
    int c;

    control_a = panel_control;
    this_plan = page_choice_2;
    flag_3 = 0;
    close_panel(0);
    if (page_context == 6) {
        this_team = player_team;
        this_plan = 2;
    }
    else {
        this_team = page_choice_1;
    }
    if (control_a != 0) {
        unsaved_changes = 1;
    }
    switch (control_a) {
    case 0:
        draw_car_name_button(1);
        break;
    case 1:
        count_9 = 0;
        count_7 = count_9;
        if (page_context == 6) {
            for (c = 0; c < 3; c++) {
                count_7++;
                if (copy_car_plans(page_choice_1, page_choice_2, this_team, c) != 0) {
                    count_9++;
                }
            }
        }
        else {
            for (c = 0; c < 3; c++) {
                if (c != page_choice_2) {
                    count_7++;
                    if (copy_car_plans(page_choice_1, page_choice_2, this_team, c) != 0) {
                        count_9++;
                    }
                }
            }
        }
        if (count_9 == count_7) {
            show_message(main_window, load_text(0x3bac), load_title(0x1af8), 0);
        }
        else {
            if (count_9 != 0) {
                show_message(main_window, load_text(0x3bb0), load_title(0x1af8), 0);
                goto LAB_0045f8ab;
            }
        }
    LAB_0045f8ab:
        ;
        draw_mechanics_bar(0x56, 0x3a, 1);
        break;
    case 2:
        switch (this_plan) {
        case 0:
            c = 1;
            break;
        case 1:
            c = 0;
            break;
        case 2:
            c = 0;
            break;
        }
        if (copy_car_plans(page_choice_1, page_choice_2, this_team, c) != 0) {
            show_message(main_window, load_text(0x3bac), load_title(0x1af8), 0);
        }
        draw_mechanics_bar(0x56, 0x3a, 1);
        break;
    case 3:
        switch (this_plan) {
        case 0:
            c = 2;
            break;
        case 1:
            c = 2;
            break;
        case 2:
            c = 1;
            break;
        }
        if (copy_car_plans(page_choice_1, page_choice_2, this_team, c) != 0) {
            show_message(main_window, load_text(0x3bac), load_title(0x1af8), 0);
        }
        flag_3 = 1;
        break;
    case 4:
        if (page_context == 6) {
            if (copy_car_plans(page_choice_1, page_choice_2, this_team, 2) != 0) {
                show_message(main_window, load_text(0x3bac), load_title(0x1af8), 0);
            }
        }
        else {
            save_or_load(0x100, "");
        }
        draw_mechanics_bar(0x56, 0x3a, 1);
        break;
    case 5:
        if (save_or_load(0x200, "") != 0) {
            return;
        }
        else {
            if (network.mode != 0) {
                send_car_setup(TO_OTHERS, page_choice_1, page_choice_2);
            }
            flag_3 = 1;
        }
        break;
    }
    if (flag_3 != 0) {
        reload_part_pictures();
    }
    else {
        if (page_draw == (int)draw_internals_page) {
            draw_mechanics_bar(0x56, 0x3a, 1);
        }
        else {
            if (page_draw == (int)draw_externals_page) {
                draw_mechanics_bar(0x56, 0x3a, 1);
            }
        }
        draw_team_bar(1);
    }
}
