/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045bae0.

#include "text.h"
#include "rules.h"
#include "part.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern char text_buffer[];
extern int control_pictures;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern unsigned char part_count[];
extern int component_names[];
extern int load_file_block();
extern int show_message();
extern int show_message_box();
extern int fitted_part();
extern int chassis_parts_score();
extern int take_spare_parts();
extern int book_payment();
extern int take_mechanics_work();
extern int newest_part();
extern int component_has_choice();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int fit_part(int team, int seat, int component, int other_part, int show_picture)
{
    int result_2;
    int cost_5;
    int the_component;
    int part_index;
    char other_name[232];

    result_2 = 0;
    if (component_has_choice(component) == 0) {
        return 0;
    }
    if (part_count[component] - 1 == other_part) {
        part_index = newest_part(team, component);
    }
    else {
        part_index = other_part;
    }
    if (part_index >= 0x10) {
        return 0;
    }
    if (rules.newest_legal_part[component] < part_index && teams[team].control == 1) {
        sprintf((int)other_name, load_text(0x1a50), component_names[component]);
        if (show_message(main_window, (int)other_name, load_title(0x1a51), 0x104) == 7) {
            return 0;
        }
    }
    if (take_spare_parts(team, other_part) == 0) {
        sprintf((int)other_name, load_text(0x3bb1), component_names[component]);
        show_message_box(main_window, (int)other_name, load_title(0x1a51), 0);
        return 0;
    }
    cost_5 = parts[(component << 4) + other_part].cost;
    if (teams[team].cash >= cost_5 && take_mechanics_work(team, 0xa) == 1) {
        result_2 = 1;
        book_payment(team, 0xf, cost_5);
        chassis[team][seat].condition[component] = 0x64;
        if (teams[team].best_part[component] < part_index && component != 0xa) {
            chassis[team][seat].laps_used[component] = 0;
        }
        chassis[team][seat].weight = chassis_parts_score(team, seat);
        fitted_part(team, seat, component, other_part, 1);
        teams[team].best_part[component] = teams[team].best_part[component] > part_index ? teams[team].best_part[component] : part_index;
        if (show_picture == 1 && teams[team].control == 1) {
            if (component >= 0xb) {
                the_component = component - 0xb;
            }
            else {
                the_component = component;
            }
            sprintf((int)other_name, "part\\part%d.edy", component);
            load_file_block((int)other_name, the_component * 0x14a0 + control_pictures, 0x14a0, other_part);
        }
    }
    else {
        if (teams[team].control == 1) {
            cost_5 = parts[(component << 4) + other_part].cost;
            if (teams[team].cash < cost_5) {
                show_message(main_window, load_text(0x1a52), load_title(0x1a53), 0);
            }
        }
    }
    return result_2;
}
