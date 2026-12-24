/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e1190.

#include "team.h"
#include "text.h"
#include "sponsor.h"
#include "chassis.h"
#include "rules.h"
#include "settings.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern unsigned char advice_number;
extern char text_file_buffer[];
extern int app_instance;
extern char advice_was_written;
extern int research_line_names[];
extern int page_choice_2;
extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern int sponsor_names[];
extern char setup_error_found;
extern int has_setup_ideas;
extern int component_names[];
extern int reported_car;
extern unsigned short DAT_0069cefc;
extern char DAT_0069ced4[];
extern int part_name();
extern int trim_name();
extern int sponsor_is_available();
extern int brake_balance_error();
extern int chassis_is_too_heavy();
extern int top_gear_is_wrong();
extern int gear_ratio_error();
extern int tyre_pressure_error();
extern int centre_of_gravity_error();
extern int wing_angle_for_weather();
extern int wing_reference_angle();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcat();
extern int strcpy();
extern int strrchr();

void write_setup_advice(int format)
{
    char text_a[300];
    char *found_8;
    int flag_7;
    int condition_o;
    int other_part;
    int flag_8;
    int name_number_a;
    char text[300];
    int part_name_4;
    int k;
    int name_m;
    char trimmed_6[300];
    int part_j;
    int the_first;
    int step_work[9];
    int reference_angle;
    int this_counter;
    int component_o;
    int n;
    int end_component;
    char this_text[300];
    char text_j[5000];
    int this_first_work[9];
    int other_component_8;
    int line_progress_n;

    flag_7 = 0;
    this_first_work[0] = 0x3e8;
    this_first_work[1] = 0x3e8;
    this_first_work[2] = 0x7d0;
    this_first_work[3] = 0x32;
    this_first_work[4] = 0xa;
    this_first_work[5] = 0xc8;
    this_first_work[6] = 0x15e;
    this_first_work[7] = 0x64;
    this_first_work[8] = 0x1f4;
    step_work[0] = 0x1f4;
    step_work[1] = 0x1f4;
    step_work[2] = 0x1f4;
    step_work[3] = 0xa;
    step_work[4] = 5;
    step_work[5] = 0x32;
    step_work[6] = 0x32;
    step_work[7] = 0xa;
    step_work[8] = 0x19;
    name_m = 0;
    flag_8 = 0;
    switch (advice_number) {
    case 0x26:
    case 0x27:
        advice_was_written = 0;
        setup_error_found = 0;
        if (has_setup_ideas == 0 && (settings.game_options & 8) == 0) {
            strcpy((int)text_file_buffer, load_text(0x22ba));
            return;
        }
        if (advice_number == 0x26) {
            switch (brake_balance_error(player_team, reported_car)) {
            case 1:
                strcpy((int)this_text, load_text(0x23b6));
                strcat((int)text_file_buffer, (int)this_text);
                advice_was_written = 1;
                break;
            case 2:
                strcpy((int)this_text, load_text(0x23b7));
                strcat((int)text_file_buffer, (int)this_text);
                advice_was_written = 1;
                break;
            }
            if (top_gear_is_wrong(player_team, reported_car) > 0) {
                switch (gear_ratio_error(player_team, reported_car)) {
                case 1:
                    strcpy((int)this_text, load_text(0x3b5a));
                    break;
                case 2:
                    strcpy((int)this_text, load_text(0x3b59));
                    break;
                case 3:
                    strcpy((int)this_text, load_text(0x3b5b));
                    break;
                default:
                    strcpy((int)this_text, load_text(0x242e));
                    break;
                }
                strcat((int)text_file_buffer, (int)this_text);
                advice_was_written = 1;
            }
        }
        else {
            switch (tyre_pressure_error(player_team, reported_car)) {
            case 1:
                strcat((int)text_file_buffer, load_text(0x2435));
                advice_was_written = 1;
                break;
            case 2:
                strcat((int)text_file_buffer, load_text(0x2434));
                advice_was_written = 1;
                break;
            }
            if (chassis_is_too_heavy(player_team, reported_car) == 1) {
                strcpy((int)this_text, load_text(0x23b5));
                strcat((int)text_file_buffer, (int)this_text);
                advice_was_written = 1;
            }
            else {
                switch (centre_of_gravity_error(player_team, reported_car)) {
                case 1:
                    strcpy((int)this_text, load_text(0x23b8));
                    strcat((int)text_file_buffer, (int)this_text);
                    advice_was_written = 1;
                    break;
                case 2:
                    strcpy((int)this_text, load_text(0x23b9));
                    strcat((int)text_file_buffer, (int)this_text);
                    advice_was_written = 1;
                    break;
                }
            }
            reference_angle = wing_reference_angle();
            if (chassis[player_team][reported_car].rear_wing < reference_angle) {
                strcpy((int)this_text, load_text(0x2426));
                strcat((int)text_file_buffer, (int)this_text);
                advice_was_written = 1;
                flag_8 = 1;
            }
            if (chassis[player_team][reported_car].rear_wing > reference_angle) {
                strcpy((int)this_text, load_text(0x23bb));
                strcat((int)text_file_buffer, (int)this_text);
                flag_8 = 1;
                advice_was_written = 1;
            }
            reference_angle = wing_angle_for_weather();
            if (chassis[player_team][reported_car].front_wing < reference_angle) {
                strcpy((int)this_text, load_text(0x2427));
                advice_was_written = 1;
                strcat((int)text_file_buffer, (int)this_text);
                flag_8 = 1;
            }
            if (chassis[player_team][reported_car].front_wing > reference_angle) {
                strcpy((int)this_text, load_text(0x23ba));
                strcat((int)text_file_buffer, (int)this_text);
                advice_was_written = 1;
                flag_8 = 1;
            }
        }
        reference_angle = rand() * 0x14 / 0x7fff;
        if (advice_number == 0x26) {
            the_first = 0;
            end_component = 7;
        }
        else {
            if (advice_number == 0x27) {
                the_first = 0xb;
                end_component = 0x12;
            }
        }
        condition_o = 0x64;
        for (component_o = the_first; component_o <= end_component; component_o++) {
            if (chassis[page_choice_1][page_choice_2].condition[component_o] < condition_o) {
                condition_o = chassis[page_choice_1][page_choice_2].condition[component_o];
                other_component_8 = component_o;
            }
        }
        if (condition_o < 0x14) {
            sprintf((int)this_text, load_text(0x23bc), component_names[other_component_8]);
            strcat((int)text_file_buffer, (int)this_text);
            advice_was_written = 1;
        }
        else {
            if (reference_angle > 5 && reference_angle < 0xc) {
                for (component_o = the_first; component_o < end_component; component_o++) {
                    part_name(player_team, reported_car, component_o, 0, (int)&other_part);
                    for (part_j = rules.newest_legal_part[component_o] - 1; part_j >= 0; part_j--) {
                        name_number_a = ((unsigned char (*)[16])(&teams[player_team].part_owned[0][part_j]))[component_o][0];
                        if (name_number_a != 0x10 && name_number_a > other_part && rules.newest_legal_part[component_o] >= name_number_a) {
                            name_m = part_name(player_team, reported_car, component_o, name_number_a, (int)&other_part);
                            part_name_4 = component_names[component_o];
                            part_j = 0;
                        }
                    }
                }
                if (part_name_4 != 0 && name_m != 0) {
                    sprintf((int)this_text, load_text(0x22bc), part_name_4, name_m);
                    strcat((int)text_file_buffer, (int)this_text);
                    advice_was_written = 1;
                }
            }
        }
        if (setup_error_found == 0 && advice_was_written == 0) {
            strcat((int)text_file_buffer, load_text(0x22bb));
        }
        if (rand() * 0x19 / 0x7fff < 1) {
            has_setup_ideas = 0;
        }
        else {
            has_setup_ideas = 1;
        }
        return;
    case 0x25:
        this_counter = -1;
        for (component_o = 0; component_o < 0x1a; component_o++) {
            if (sponsor_is_available(player_team, component_o, 0x10) != 0) {
                if (sponsors[component_o].team != player_team) {
                    sprintf((int)this_text, load_text(0x22bd), sponsor_names[component_o]);
                    strcpy((int)text_file_buffer, (int)this_text);
                    break;
                }
            }
            else {
                if (sponsors[component_o].team == player_team) {
                    sprintf((int)this_text, load_text(0x22be), sponsor_names[component_o]);
                    strcpy((int)text_file_buffer, (int)this_text);
                    break;
                }
            }
        }
        if (component_o == 0x1a) {
            if (teams[player_team].cash < 0xf4240) {
                strcpy((int)text_file_buffer, load_text(0x22bf));
            }
            else {
                for (n = 0; n < 0x1a; n++) {
                    if ((this_counter == -1 || sponsors[n].money_left > sponsors[this_counter].money_left) && (int)((unsigned int)sponsors[n].budget >> 1) <= sponsors[n].money_left) {
                        this_counter = n;
                    }
                }
                if (this_counter > -1) {
                    sprintf((int)this_text, load_text(0x22c0), trim_name(sponsor_names[this_counter], (int)trimmed_6));
                    strcpy((int)text_file_buffer, (int)this_text);
                    return;
                }
                else {
                    strcpy((int)text_file_buffer, load_text(0x22c1));
                    return;
                }
            }
        }
        return;
    case 0x21:
        this_text[0] = 0;
        trimmed_6[0] = 0;
        text[0] = 0;
        reference_angle = 0;
        for (component_o = 0; component_o < 9; component_o++) {
            if ((1 << component_o & rules.banned_driver_aids) != 0) {
                reference_angle++;
                strcat((int)this_text, research_line_names[component_o]);
                strcat((int)this_text, ", ");
                if (reference_angle % 3 == 0) {
                    strcat((int)this_text, "~");
                }
            }
        }
        found_8 = (char *)strrchr((int)this_text, 0x2c);
        *found_8 = 0x2e;
        found_8++;
        *found_8 = 0;
        text_a[0] = 0;
        for (k = 0; k < 9; k++) {
            line_progress_n = teams[player_team].line_progress[k] / 0xa * step_work[k] + this_first_work[k];
            if (teams[player_team].line_done[k].design >= line_progress_n >> 1) {
                strcat((int)text_a, research_line_names[k]);
                strcat((int)text_a, ",");
                if (teams[player_team].line_done[k].engineering >= line_progress_n >> 1) {
                    strcat((int)text, research_line_names[k]);
                    strcat((int)text, ",");
                }
            }
            if (teams[player_team].line_progress[k] != 0) {
                flag_7 = 1;
            }
        }
        if (text_a[0] != 0) {
            found_8 = (char *)strrchr((int)text_a, 0x2c);
            *found_8 = 0x2e;
            found_8++;
            *found_8 = 0;
            sprintf((int)trimmed_6, load_text(0x239a), (int)text_a);
            if (text[0] != 0) {
                found_8 = (char *)strrchr((int)text, 0x2c);
                *found_8 = 0x2e;
                found_8++;
                *found_8 = 0;
                strcpy((int)text_a, (int)text);
                sprintf((int)text, load_text(0x239b), (int)text_a);
            }
            else {
                text[0] = 0;
            }
        }
        else {
            strcpy((int)trimmed_6, load_text(0x22c1));
            text[0] = 0;
        }
        if (flag_7 == 0) {
        }
        strcpy((int)trimmed_6, load_text(0x239e));
        sprintf((int)text_j, format, (int)this_text, (int)trimmed_6, (int)text);
        strcpy(format, (int)text_j);
        return;
    default:
        return;
    }
}
