/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00440b00.

#include "control.h"
#include "engine.h"
#include "staff.h"

extern int page_choice_2;
extern int page_choice_3;
extern char mechanic_names[];
extern char engine_names[];
extern char engineer_names[];
extern char designer_names[];
extern char commercial_manager_names[];
extern char manufacturer_names[];
extern int mouse_y;
extern char panel_text[];
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int shade_area();
extern int show_customise_game_panel();
extern int draw_customise_engine_row();
extern int show_swap_team_panel();
extern int next_panel_text_field();
extern int save_or_load();
extern int strcpy();

void customise_engine_panel_action(void)
{
    int first_control;
    char *ability_2;
    int height;
    int person_2;

    height = 0x14;
    if (page_choice_2 == 5) {
        first_control = 0x22;
    }
    else {
        first_control = 0x10;
    }
    page_choice_3 = (mouse_y - 0x4e) / height;
    switch (panel_control) {
    case -1:
        if (page_choice_2 == 5) {
            next_panel_text_field(2, 0x21);
        }
        else {
            next_panel_text_field(3, 0xf);
        }
        return;
    case 1:
        save_or_load(9, "gptmp.~tm");
    case 0:
        close_panel(4);
        show_customise_game_panel();
        return;
    case 2:
        if (page_choice_2 != 5) {
            if (page_choice_3 < 0xd) {
                close_panel(4);
                show_swap_team_panel();
                return;
            }
            else {
                return;
            }
        }
    default:
        if ((ui_mode == 0xa ? panel_controls[panel_control].value : page_controls[active_control].value) == 1 || (ui_mode == 0xa ? panel_controls[panel_control].value : page_controls[active_control].value) == 2) {
            person_2 = (panel_control - first_control) / 2;
            switch (page_choice_2) {
            case 1:
                ability_2 = &designers[person_2].ability;
                break;
            case 2:
                ability_2 = &engineers[person_2].ability;
                break;
            case 3:
                ability_2 = &mechanics[person_2].ability;
                break;
            case 4:
                ability_2 = &commercial_managers[person_2].ability;
                break;
            case 5:
                ability_2 = &engines[person_2].quality;
                break;
            }
            if ((ui_mode == 0xa ? panel_controls[panel_control].value : page_controls[active_control].value) == 1 && (unsigned char)*ability_2 > 0) {
                (*ability_2)--;
            }
            else {
                if ((ui_mode == 0xa ? panel_controls[panel_control].value : page_controls[active_control].value) == 2 && (unsigned char)*ability_2 < 9) {
                    (*ability_2)++;
                }
            }
            person_2 <<= 1;
            person_2 += first_control;
            shade_area(panel_controls[person_2].left + 0x14, panel_controls[person_2].top, 0x50, 0x14, 0x400);
            draw_customise_engine_row((person_2 - first_control) / 2, 1);
        }
        else {
            if (page_choice_2 == 5) {
                person_2 = panel_control - 2 >> 1;
                panel_control = person_2 * 2 + 2;
            }
            else {
                person_2 = panel_control - 3;
            }
            switch (page_choice_2) {
            case 1:
                strcpy((int)(designer_names + designers[person_2].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 2:
                strcpy((int)(engineer_names + engineers[person_2].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 3:
                strcpy((int)(mechanic_names + mechanics[person_2].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 4:
                strcpy((int)(commercial_manager_names + commercial_managers[person_2].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 5:
                strcpy((int)(engine_names + engines[person_2].name * 0x14), (int)(panel_text + panel_control * 0x32));
                strcpy((int)(manufacturer_names + engines[person_2].manufacturer * 0x14), (int)(panel_text + (panel_control + 1) * 0x32));
                break;
            }
        }
        return;
    }
}
