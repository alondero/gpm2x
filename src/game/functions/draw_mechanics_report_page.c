/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00465ab0.
//
// (rival_chassis + 0) adds no code. The exact code compares the acceleration with the smallest value in memory; for
// the largest value two lines above the plain spelling does that, and no order or cast tried serves both.


#include "text.h"

extern char compare_unsigned[];
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char season_number;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern unsigned char part_count[];
extern int component_names[];
extern int draw_text();
extern int draw_line();
extern int text_width();
extern int draw_bevel();
extern int driver_name();
extern int draw_picture();
extern int draw_page_background();
extern int load_helmet();
extern int find_driver();
extern int part_name();
extern int work_out_performance();
extern int draw_page_title();
extern int draw_range_bar();
extern int driver_aids_are_outdated();
extern int gearbox_is_strong_enough();
extern int cooling_is_good_enough();
extern int part_can_be_changed();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memset();
extern int qsort();
extern int sprintf();
extern int strcat();
extern int strchr();
extern int strcpy();

// Below the declarations, because above them it would change the operand order.
#include "rules.h"
#include "engine.h"
#include "part.h"
#include "chassis.h"
#include "team.h"

/* The best and the worst value of all cars: parts 0 to 18, research lines 19 to 27, then what the engine and the car reach. */
struct range {
    int most;
    int least;
    int unknown_08;
};

/* The parts that can be changed, sorted by condition; 100 is as new. */
struct part_condition {
    int condition;
    unsigned char component;
};

void draw_mechanics_report_page(void)
{
    int count_8;
    int part_9;
    struct chassis *the_own_chassis;
    int line_progress_5;
    int n;
    int g;
    int the_first;
    int team_m;
    int this_component;
    int shown_components_4[4];
    struct part_condition the_parts[28];
    char reasons_5[8][100];
    int unread_2;
    struct chassis *rival_chassis;
    int i;
    int entry_4;
    struct range range_2[40];
    int the_text;
    int y;
    int width_m;
    int the_table_top;
    char this_text[500];
    int value;
    int the_last;
    int seat_a;
    int smallest;
    int the_height;

    g = 0xaa;
    width_m = 0x190;
    y = 0x6e;
    the_height = 0x10;
    shown_components_4[0] = 0xc;
    shown_components_4[1] = 0xb;
    shown_components_4[2] = 1;
    shown_components_4[3] = 0x11;
    work_out_performance(0);
    memset((int)range_2, 0, 0x1e0);
    for (entry_4 = 0; entry_4 < 0x28; entry_4++) {
        range_2[entry_4].least = 0x7fff;
    }
    the_own_chassis = &chassis[page_choice_1][page_choice_2];
    for (team_m = 0; team_m < 0xd; team_m++) {
        if (teams[team_m].control != 2) {
            for (seat_a = 0; seat_a < 3; seat_a++) {
                rival_chassis = &chassis[team_m][seat_a];
                for (this_component = 0; this_component < 0x13; this_component++) {
                    part_name(team_m, seat_a, this_component, 0, (int)&line_progress_5);
                    if (range_2[this_component].most < line_progress_5) {
                        range_2[this_component].most = line_progress_5;
                    }
                    if (range_2[this_component].least > line_progress_5) {
                        range_2[this_component].least = line_progress_5;
                    }
                }
                for (this_component = 0; this_component < 9; this_component++) {
                    line_progress_5 = teams[team_m].line_progress[this_component];
                    if (range_2[this_component + 0x13].most < line_progress_5) {
                        range_2[this_component + 0x13].most = line_progress_5;
                    }
                    if (range_2[this_component + 0x13].least > line_progress_5) {
                        range_2[this_component + 0x13].least = line_progress_5;
                    }
                }
                if (rival_chassis->acceleration > range_2[31].most) {
                    range_2[31].most = rival_chassis->acceleration;
                }
                if ((rival_chassis + 0)->acceleration < range_2[31].least) {
                    range_2[31].least = rival_chassis->acceleration;
                }
                if (rival_chassis->top_speed > range_2[30].most) {
                    range_2[30].most = rival_chassis->top_speed;
                }
                if (rival_chassis->top_speed < range_2[30].least) {
                    range_2[30].least = rival_chassis->top_speed;
                }
                if (rival_chassis->corner_penalty > range_2[32].most) {
                    range_2[32].most = rival_chassis->corner_penalty;
                }
                if (rival_chassis->corner_penalty < range_2[32].least) {
                    range_2[32].least = rival_chassis->corner_penalty;
                }
                if (rival_chassis->air_penalty > range_2[34].most) {
                    range_2[34].most = rival_chassis->air_penalty;
                }
                if (rival_chassis->air_penalty < range_2[34].least) {
                    range_2[34].least = rival_chassis->air_penalty;
                }
                if (engines[teams[team_m].engine].horsepower > range_2[33].most) {
                    range_2[33].most = engines[teams[team_m].engine].horsepower;
                }
                if (engines[teams[team_m].engine].horsepower < range_2[33].least) {
                    range_2[33].least = engines[teams[team_m].engine].horsepower;
                }
            }
        }
    }
    draw_page_background(0x5b);
    draw_page_title();
    text_colour = 0xb;
    draw_text(load_text(0x264e), 0x1e, 0x4a, 4);
    if (page_context == 7) {
        entry_4 = find_driver(page_choice_1, page_choice_2) - 1;
        if (entry_4 != -1) {
            load_helmet(entry_4);
            draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
            text_colour = 0xb;
            draw_text(driver_name(entry_4), 0x212 - text_width(driver_name(entry_4), 0), 0x2d, 0);
        }
        else {
            draw_text(load_text(0x19e8), 0x212 - text_width(load_text(0x19e8), 0), 0x2d, 0);
        }
    }
    text_colour = 0xdc;
    for (i = 0; i < 6; i++) {
        this_text[0] = 0;
        count_8 = 0;
        switch (i) {
        case 0:
            value = the_own_chassis->top_speed;
            the_last = range_2[30].most;
            the_first = 0;
            if (engines[teams[page_choice_1].engine].horsepower != range_2[33].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), load_text(0x265a));
            }
            if ((rules.banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != range_2[21].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[21]);
            }
            if (the_own_chassis->part[5] != range_2[5].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[5]);
            }
            if (the_own_chassis->part[6] != range_2[6].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[6]);
            }
            if (count_8 > 3) {
                count_8 = 3;
            }
            if (count_8 == 0) {
                strcpy((int)this_text, load_text(0x2658));
                value = the_last;
            }
            else {
                sprintf((int)this_text, load_text(count_8 + 0x264f), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
            }
            if (gearbox_is_strong_enough(page_choice_1, page_choice_2, engines[teams[page_choice_1].engine].horsepower) == 0) {
                strcat((int)this_text, "~");
                strcat(strchr((int)this_text, 0), load_text(0x2657));
            }
            if (cooling_is_good_enough(page_choice_1, page_choice_2) == 0) {
                strcat((int)this_text, "~");
                strcat(strchr((int)this_text, 0), load_text(0x265b));
                for (n = 0; n < 4; n++) {
                    this_component = shown_components_4[n];
                    if (part_can_be_changed(page_choice_1, page_choice_2, this_component) != 0) {
                        part_name(page_choice_1, page_choice_2, this_component, 0, (int)&part_9);
                        if (teams[player_team].part_owned[this_component][part_9 + 1] < 0x10) {
                            sprintf(strchr((int)this_text, 0), load_text(0x265e), component_names[this_component]);
                            entry_4 = 0;
                            n = 0x64;
                        }
                    }
                }
                if (n < 0x64) {
                    for (n = 0; n < 4; n++) {
                        this_component = shown_components_4[n];
                        if (teams[player_team].part_owned[this_component][part_count[this_component] - 1] != part_count[this_component] - 1) {
                            sprintf(strchr((int)this_text, 0), load_text(0x265f), component_names[this_component]);
                            entry_4 = 0;
                            n = 0x64;
                        }
                    }
                }
            }
            break;
        case 1:
            value = the_own_chassis->acceleration;
            the_last = range_2[31].most;
            the_first = 0;
            if ((rules.banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != range_2[21].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[21]);
            }
            if ((rules.banned_driver_aids & 0x40) == 0 && teams[page_choice_1].line_progress[6] != range_2[25].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[25]);
            }
            if ((rules.banned_driver_aids & 0x20) == 0 && teams[page_choice_1].line_progress[5] != range_2[24].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[24]);
            }
            if (the_own_chassis->part[6] != range_2[6].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[6]);
            }
            if (count_8 == 0) {
                strcpy((int)this_text, load_text(0x2659));
                value = the_last;
            }
            else {
                if (count_8 > 3) {
                    count_8 = 3;
                }
                sprintf((int)this_text, load_text(count_8 + 0x264f), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
            }
            break;
        case 2:
            value = range_2[34].most + range_2[34].least - the_own_chassis->air_penalty;
            the_last = range_2[34].most;
            the_first = range_2[34].least;
            count_8 = 0;
            if (the_own_chassis->season_built < season_number) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), load_text(0x265d));
            }
            if (the_own_chassis->part[14] != range_2[14].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[14]);
            }
            if (the_own_chassis->part[13] != range_2[13].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[13]);
            }
            if (the_own_chassis->part[11] != range_2[11].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[11]);
            }
            if ((rules.banned_driver_aids & 0x10) == 0 && teams[page_choice_1].line_progress[4] != range_2[23].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[23]);
            }
            if (the_own_chassis->part[17] != range_2[17].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[17]);
            }
            if (the_own_chassis->part[12] != range_2[12].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[12]);
            }
            if (the_own_chassis->part[18] != range_2[18].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[18]);
            }
            if (count_8 == 0) {
                strcpy((int)this_text, load_text(0x2660));
                value = the_last;
            }
            else {
                if (count_8 > 3) {
                    count_8 = 3;
                }
                sprintf((int)this_text, load_text(count_8 + 0x264f), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
            }
            break;
        case 3:
            value = range_2[32].most + range_2[32].least - the_own_chassis->corner_penalty;
            the_last = range_2[32].most;
            the_first = range_2[32].least;
            if ((rules.banned_driver_aids & 0x100) == 0 && teams[page_choice_1].line_progress[8] != range_2[27].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[27]);
            }
            if ((rules.banned_driver_aids & 0x80) == 0 && teams[page_choice_1].line_progress[7] != range_2[26].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[26]);
            }
            if ((rules.banned_driver_aids & 8) == 0 && teams[page_choice_1].line_progress[3] != range_2[22].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[22]);
            }
            if ((rules.banned_driver_aids & 1) == 0 && teams[page_choice_1].line_progress[0] != range_2[19].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[19]);
            }
            if (driver_aids_are_outdated(page_choice_1, page_choice_2) != 0) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[6]);
            }
            if (the_own_chassis->part[4] != range_2[4].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[4]);
            }
            if (the_own_chassis->part[3] != range_2[3].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[3]);
            }
            if (the_own_chassis->part[8] != range_2[7].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[7]);
            }
            if ((rules.banned_driver_aids & 2) == 0 && teams[page_choice_1].line_progress[1] != range_2[20].most) {
                strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[20]);
            }
            if (count_8 == 0) {
                strcpy((int)this_text, load_text(0x265c));
                value = the_last;
            }
            else {
                if (count_8 > 3) {
                    count_8 = 3;
                }
                do {
                    sprintf((int)this_text, load_text(count_8 + 0x264f), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
                    count_8--;
                } while (text_width((int)this_text, 0) > 0x1ae);
            }
            for (entry_4 = 0; entry_4 < 0x13; entry_4++) {
                if (the_own_chassis->laps_used[entry_4] == 0 && part_can_be_changed(team_m, seat_a, entry_4) != 0) {
                    sprintf((int)this_text, load_text(0x2709), component_names[entry_4]);
                    break;
                }
            }
            if (teams[page_choice_1].chassis_test_laps < 0x12c) {
                strcpy((int)this_text, load_text(0x2710));
            }
            if (teams[page_choice_1].engine_test_laps < 0x64) {
                strcpy((int)this_text, load_text(0x2710));
            }
            break;
        case 5:
            value = the_own_chassis->weight;
            the_last = rules.minimum_weight;
            the_first = 0;
            if (the_last > value) {
                sprintf((int)this_text, load_text(0x2648), the_last - value);
            }
            else {
                if (the_last == value) {
                    sprintf((int)this_text, load_text(0x2649));
                }
                else {
                    sprintf((int)this_text, load_text(0x264a), value - the_last);
                    strcat((int)this_text, "~");
                    for (this_component = 0; this_component < 0x13 && count_8 < 3; this_component++) {
                        if (part_can_be_changed(page_choice_1, page_choice_2, this_component) != 0) {
                            part_name(page_choice_1, page_choice_2, this_component, 0, (int)&part_9);
                            for (entry_4 = 0xf; entry_4 >= 0; entry_4--) {
                                if (((unsigned char (*)[16])(&teams[player_team].part_owned[0][entry_4]))[this_component][0] < part_count[this_component] && parts[(this_component << 4) + part_9].score > parts[(this_component << 4) + entry_4].score) {
                                    strcpy((int)((char *)reasons_5 + count_8++ * 100), component_names[this_component]);
                                    entry_4 = 0;
                                }
                            }
                        }
                    }
                    if (count_8 > 3) {
                        count_8 = 3;
                    }
                    if (count_8 != 0) {
                        sprintf(strchr((int)this_text, 0), load_text(count_8 + 0x2661), (int)reasons_5[0], (int)reasons_5[1], (int)reasons_5[2], (int)reasons_5[3]);
                    }
                }
            }
            the_last <<= 1;
            break;
        case 4:
            unread_2 = 0;
            smallest = 0x7fff;
            value = 0;
            the_first = 0;
            this_component = 0;
            the_last = 0;
            for (entry_4 = 0; entry_4 < 0x13; entry_4++) {
                if (part_can_be_changed(page_choice_1, page_choice_2, entry_4) != 0) {
                    the_last += 0x64;
                    value += the_own_chassis->condition[entry_4];
                    the_parts[this_component].condition = the_own_chassis->condition[entry_4];
                    the_parts[this_component].component = (char)entry_4;
                    this_component++;
                }
            }
            qsort((int)the_parts, this_component, 6, (int)compare_unsigned);
            if (the_parts[0].condition == 0x64) {
                strcpy((int)this_text, load_text(0x264b));
            }
            else {
                if ((unsigned int)the_parts[0].condition >= 0x5a) {
                    strcpy((int)this_text, load_text(0x3b88));
                }
                else {
                    if (the_parts[0].condition == 0) {
                        sprintf((int)this_text, load_text(0x264c), component_names[the_parts[0].component]);
                    }
                    else {
                        sprintf((int)this_text, load_text(0x264d), component_names[the_parts[0].component], the_own_chassis->condition[the_parts[0].component], component_names[the_parts[1].component], the_own_chassis->condition[the_parts[1].component], component_names[the_parts[2].component], the_own_chassis->condition[the_parts[2].component]);
                        if (text_width((int)this_text, 0) > 0x1ae || the_parts[2].condition == 0x64) {
                            sprintf((int)this_text, load_text(0x2653), component_names[the_parts[0].component], the_own_chassis->condition[the_parts[0].component], component_names[the_parts[1].component], the_own_chassis->condition[the_parts[1].component]);
                            if (text_width((int)this_text, 0) > 0x1ae || the_parts[1].condition == 0x64) {
                                sprintf((int)this_text, load_text(0x26fe), component_names[the_parts[0].component], the_own_chassis->condition[the_parts[0].component]);
                            }
                        }
                    }
                }
            }
            break;
        }
        the_table_top = y;
        text_colour = 0xdc;
        draw_text(load_text(i + 0x25f8), 0x1e, y + 2, 0);
        if (i == 5) {
            draw_range_bar(g, y, width_m, the_height, 0xdc, 0x19, the_first, value, the_last, 0);
            draw_line((width_m >> 1) + g, y - 2, (width_m >> 1) + g, the_height + y + 2, 0xa);
        }
        else {
            draw_range_bar(g, y, width_m, the_height, 0x5b, 0xe0, the_first, value, the_last, 0);
        }
        text_colour = 0xb;
        draw_text((int)this_text, g, y + 0x13, 0);
        the_text = (int)this_text;
        while ((the_text = strchr(the_text, 0x7e)) != 0) {
            y += 0x10;
            the_text++;
        }
        y += 0x28;
        draw_bevel(0x19, the_table_top - 5, 0x262, y - 5, 0xa, 0xa, 0);
        draw_line(g - 5, the_table_top - 5, g - 5, y - 5, 0xa);
    }
}
