/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004df870.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "window.h"
#include "rules.h"
#include "team.h"
#include "chassis.h"

extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern char small_pictures;
extern char part_count[];
extern short current_year;
extern unsigned char * research_line_names[];
extern unsigned char * component_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int upper_case(unsigned char *text);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
unsigned char * newest_part(int team, int component);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);
int sprintf();
int strcpy();

void draw_rules_page(void)
{
    unsigned int ban_4;
    UINT part_or_text;
    unsigned int x_2;
    char ccc[92];
    int jjj;
    unsigned int fff;
    unsigned int iii;
    int y_3;
    int change_bit_6;
    char text[92];
    unsigned int x_a;
    int part_index;
    unsigned int changed_2;

    jjj = 0;
    x_2 = 0x43;
    x_a = 0x5a;
    iii = 0x118;
    fff = 0x19a;
    if (page_choice_1 == 3) {
        draw_page_background(0x6a);
    }
    else {
        draw_page_background(0x30);
    }
    text_colour = 0xb;
    if (page_choice_1 == 3) {
        strcpy(text, load_title((unsigned int)teams[0].scenario));
        upper_case(text);
        sprintf(ccc, "%s %s", load_text(0x3b82), text);
    }
    else {
        sprintf(ccc, load_text(0x104a), (int)current_year);
    }
    draw_text_pair(load_text(0x3b3a), ccc, 0x2d, 0x38);
    if (page_choice_1 != 3) {
        text_colour = 0xdc;
        draw_text(load_text(0x104b), x_a, 0x4f, 0);
        draw_text(load_text(0x104c), iii, 0x4f, 0);
    }
    if (page_choice_1 == 0) {
        y_3 = 0x5f;
        for (jjj = 0; jjj <= 7; jjj = jjj + 1) {
            if (((jjj != 0x10) && (jjj != 0x12)) && (jjj != 10)) {
                change_bit_6 = 1 << (jjj + 9);
                text_colour = 0xb;
                draw_text(component_names[jjj], x_a, y_3, 0);
                if ((rules.newest_legal_part[jjj] == 0) &&
                    ((jjj == 0x11 || (jjj == 0xf)))) {
                    draw_text(load_text(0x104d), iii, y_3, 0);
                }
                else if ((unsigned char)part_count[jjj] - 1 ==
                    (int)rules.newest_legal_part[jjj]) {
                    draw_text(load_text(0x104e), iii, y_3, 0);
                }
                else {
                    sprintf(ccc, "%s",
                        part_name(0, 0, jjj, (int)rules.newest_legal_part[jjj], &part_or_text));
                    draw_text(ccc, iii, y_3, 0);
                }
                text_colour = 0xdc;
                if ((rules.changed_rules & change_bit_6) != 0) {
                    draw_text(load_text(0x104f), fff, y_3, 0);
                }

                part_name((int)player_team, 0, jjj, 0, &part_index);
                if ((unsigned char)part_count[jjj] - 1 == part_index) {
                    part_index = newest_part((int)player_team, jjj);
                }
                if (rules.newest_legal_part[jjj] < part_index) {
                    draw_picture(2, x_2, y_3 - 2, 0x14, 0x14, &small_pictures);
                }
                else {
                    draw_picture(3, x_2, y_3 - 2, 0x14, 0x14, &small_pictures);
                }
                y_3 = y_3 + 0x10;
            }
        }
    }
    else if (page_choice_1 == 2) {
        draw_text(load_text(0x1050), x_a, 0x5f, 0);
        sprintf(ccc, load_text(0x1051), (int)rules.engine_capacity / 10, (int)rules.engine_capacity % 10,
            (int)rules.last_engine_capacity / 10, (int)rules.last_engine_capacity % 10);
        draw_text(ccc, iii, 0x5f, 0);
        draw_text(load_text(0x1052), x_a, 0x6e, 0);
        sprintf(ccc, load_text(0x1053), (int)rules.minimum_weight);
        draw_text(ccc, iii, 0x6e, 0);
        text_colour = 0xdc;
        if ((rules.changed_rules & 0x10000000) != 0) {
            draw_text(load_text(0x104f), fff, 0x6f, 0);
        }
        if ((rules.changed_rules & 0x20000000) != 0) {
            draw_text(load_text(0x104f), fff, 0x5f, 0);
        }
        if (((chassis[player_team][0].weight < rules.minimum_weight) ||
            (chassis[player_team][1].weight < rules.minimum_weight)) ||
            (chassis[player_team][2].weight < rules.minimum_weight)) {
            draw_picture(2, x_2, 0x6d, 0x14, 0x14, &small_pictures);
        }
        else {
            draw_picture(3, x_2, 0x6d, 0x14, 0x14, &small_pictures);
        }
        draw_picture(3, x_2, 0x5d, 0x14, 0x14, &small_pictures);
        y_3 = 0x7f;
        for (jjj = 0; jjj < 9; jjj = jjj + 1) {
            text_colour = 0xb;
            ban_4 = (unsigned int)rules.banned_driver_aids & (1 << jjj);
            changed_2 = (unsigned int)((rules.changed_rules & 1 << jjj) != 0);
            draw_text(research_line_names[jjj], x_a, y_3, 0);
            if (ban_4 != 0) {
                draw_text(load_text(0x1054), iii, y_3, 0);
            }
            else {
                draw_text(load_text(0x1055), iii, y_3, 0);
            }
            text_colour = 0xdc;
            if (changed_2 != 0) {
                draw_text(load_text(0x104f), fff, y_3, 0);
            }
            if (((1 << jjj & (unsigned int)chassis[player_team][0].driver_aids)
                != 0) && (ban_4 != 0)) {
                draw_picture(2, x_2, y_3 - 2, 0x14, 0x14, &small_pictures);
            }
            else {
                draw_picture(3, x_2, y_3 - 2, 0x14, 0x14, &small_pictures);
            }
            y_3 = y_3 + 0x10;
        }
    }
    else if (page_choice_1 == 1) {
        y_3 = 0x5f;
        for (jjj = 0xb; jjj < 0x13; jjj = jjj + 1) {
            if ((jjj != 0x12) && (jjj != 0x10)) {
                change_bit_6 = 1 << (jjj + 9);
                text_colour = 0xb;
                draw_text(component_names[jjj], x_a, y_3, 0);
                if ((rules.newest_legal_part[jjj] == 0) &&
                    ((jjj == 0x11 || (jjj == 0xf)))) {
                    draw_text(load_text(0x1054), iii, y_3, 0);
                }
                else if ((unsigned char)part_count[jjj] - 1 ==
                    (int)rules.newest_legal_part[jjj]) {
                    draw_text(load_text(0x1056), iii, y_3, 0);
                }
                else {
                    sprintf(ccc, "%s",
                        part_name(0, 0, jjj, (int)rules.newest_legal_part[jjj], &part_or_text));
                    upper_case(ccc);
                    draw_text(ccc, iii, y_3, 0);
                }
                text_colour = 0xdc;
                if ((rules.changed_rules & change_bit_6) != 0) {
                    draw_text(load_text(0x104f), fff, y_3, 0);
                }

                part_name((int)player_team, 0, jjj, 0, &part_index);
                if ((unsigned char)part_count[jjj] - 1 == part_index) {
                    part_index = newest_part((int)player_team, jjj);
                }
                if (rules.newest_legal_part[jjj] < part_index) {
                    draw_picture(2, x_2, y_3 - 2, 0x14, 0x14, &small_pictures);
                }
                else {
                    draw_picture(3, x_2, y_3 - 2, 0x14, 0x14, &small_pictures);
                }
                y_3 = y_3 + 0x10;
            }
        }
    }
    else if (page_choice_1 == 3) {
        y_3 = 0x5f;
        part_or_text = (teams[0].scenario - 1) * 7 + 7;
        text_colour = 0xdc;
        for (jjj = 0; jjj < 7; jjj = jjj + 1) {
            draw_text(load_text(part_or_text), 0x3c, y_3, 0);
            part_or_text = part_or_text + 1;
            y_3 = y_3 + 0x10;
        }
    }
}
