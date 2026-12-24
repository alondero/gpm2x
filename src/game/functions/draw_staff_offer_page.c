/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004203c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "staff.h"
#include "team.h"

extern int page_choice_1;
extern char mechanic_names;
extern char team_names;
extern char engineer_names;
extern char designer_names;
extern char commercial_manager_names;
extern int offer_control_count;
extern char text_buffer[];
extern char team_logo;
extern short player_team;
extern char text_colour;
extern int page_subject;
extern char staff_kind;
extern int app_instance;
extern short current_year;
extern int control_count;
extern unsigned char * ability_names[];
extern unsigned char * morale_names[];
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_sponsorship_share_label(void);
int draw_sponsorship_share_label_2(void);
int draw_negotiation_strip(void);
int disable_control(int control);
int restore_area(int x, int y, int width, int height);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_staff_offer_page(void)
{
    int flag_k;
    int x_j;
    unsigned char *text_4;
    int team_k;
    unsigned char pictures [1024];
    int x_9;
    int x_8;
    unsigned int x;
    int x_7;
    unsigned int the_x;
    int x_5;
    char text_m [160];
    int x_d;
    int x_4;
    int x_c;
    int x_3;
    int x_b;
    unsigned int x_2;
    char flag_2;

    flag_2 = 0;
    x = 0x153;
    the_x = 0x24;
    x_c = x - the_x;
    x_3 = 0;
    x_2 = 0x1d0;
    draw_page_background(7);
    draw_negotiation_strip();
    text_colour = 0xb;
    flag_k = 0;
    switch(staff_kind) {
    case 4:
        team_k = (int)designers[page_choice_1].team;
        break;
    case 5:
        team_k = (int)engineers[page_choice_1].team;
        break;
    case 6:
        team_k = (int)mechanics[page_choice_1].team;
        break;
    case 7:
        team_k = (int)commercial_managers[page_choice_1].team;
        break;
    }
    if ((team_k < 0xd) && (teams[team_k].control != 2)) {
        load_file_block("compicon.edy", pictures, 0x400,
            teams[team_k].logo
            );
        flag_k = 1;
    }
    if (flag_k) {
        draw_picture(0, 0x23a, 0x3c, 0x20, 0x20, pictures);
    }
    draw_picture(0, 0x104, 0x3c, 0x20, 0x20, &team_logo);
    draw_panel_text(load_text(0x26aa), x_2, 0xf4, 0, 0xb);
    draw_panel_text(load_text(0x26ac), x_2, 0x105, 0, 0xc1);
    draw_panel_text(load_text(0x2690), x_2, 0x11f, 0, 0xc1);
    x_b = draw_panel_text(load_text(0x2691), x_2, 0x138, 0, 0xc1);
    if (staff_kind != 7) {
        draw_panel_text(load_text(0x26a7), x_b + 2, 0x138, 0, 100);
        draw_panel_text(load_text(0x26a8), x_2, 0x14e, 0, 100);
    }
    draw_panel_text(load_text(0x268a), x, 0x3c, 4, 0xb);
    x_9 = draw_panel_text(load_text(0x268b), x, 0x68, 0, 0xc1);
    x_b = draw_panel_text(load_text(0x268c), x, 0x75, 0, 0xc1);
    x_4 = draw_panel_text(load_text(0x268d), x, 0x83, 0, 0xc1);
    x_8 = draw_panel_text(load_text(0x26ab), 0x182, 0x83, 0, 0xc1);
    x_j = draw_panel_text(load_text(0x268e), 0x1f0, 0x83, 0, 0xc1);
    x_d = draw_panel_text(load_text(0x268f), x, 0x9c, 0, 0xc1);
    x_5 = draw_panel_text(load_text(0x2690), 0x1c4, 0x9c, 0, 0xc1);
    x_7 = draw_panel_text(load_text(0x2691), x, 0xb5, 0, 0xc1);
    if (staff_kind != 7) {
        draw_panel_text(load_text(0x2692), x_7 + 5, 0xb5, 0, 100);
        x_7 = draw_panel_text(load_text(0x2693), x_7 + 5, 0xc9, 0, 100);
    }
    draw_panel_text(load_text(0x268a), the_x, 0x3c, 4, 0xb);
    x_9 = draw_panel_text(load_text(0x268b), the_x, 0x68, 0, 0xc1);
    x_b = draw_panel_text(load_text(0x268c), the_x, 0x75, 0, 0xc1);
    x_4 = draw_panel_text(load_text(0x268d), the_x, 0x83, 0, 0xc1);
    x_8 = draw_panel_text(load_text(0x26ab), 0x54, 0x83, 0, 0xc1);
    x_j = draw_panel_text(load_text(0x268e), 0xc3, 0x83, 0, 0xc1);
    x_d = draw_panel_text(load_text(0x268f), the_x, 0x9c, 0, 0xc1);
    x_5 = draw_panel_text(load_text(0x2690), 0x96, 0x9c, 0, 0xc1);
    x_7 = draw_panel_text(load_text(0x2691), the_x, 0xb5, 0, 0xc1);
    if (staff_kind != 7) {
        draw_panel_text(load_text(0x2692), x_7 + 5, 0xb5, 0, 100);
        x_7 = draw_panel_text(load_text(0x2693), x_7 + 5, 0xc9, 0, 100);
    }
    else {
        x_7 = x_7 + 0x7d;
    }
    x_8 = x_8 - 4;
    text_colour = 0xb;
    switch(staff_kind) {
    case 4:
        draw_number(designers[page_subject].contract_length, x_5 + 5, 0x9c, 0);
        draw_money("", designers[page_subject].race_bonus, x_7 + 5,
            0xb5, 0);
        draw_money("", designers[page_subject].championship_bonus, x_7 + 5,
            0xc9, 0);
        draw_money("", designers[page_subject].salary, x_d + 5,
            0x9c, 0);
        draw_number((int)designers[page_subject].age, x_4 + 5, 0x83, 0);
        draw_text(ability_names[designers[page_subject].ability], x_j + 5, 0x83, 0
            );
        draw_text(&designer_names + designers[page_subject].id * 0x14, x_b + 5, 0x75
            , 0);
        draw_text(morale_names[designers[page_subject].morale],
            x_8 + 5, 0x83, 0);
        draw_text(load_text(0x1951), x_9 + 5, 0x69, 0);
        draw_number((int)designers[page_choice_1].age, x_4 + x_c + 5, 0x83, 0
            );
        draw_text(ability_names[designers[page_choice_1].ability],
            x_j + x_c + 5, 0x83, 0);
        text_4 = &designer_names + designers[page_choice_1].id * 0x14;
        draw_text(text_4, x_b + x_c + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            sprintf(text_m, load_text(0x1fef),
                &team_names +
                (unsigned int)teams[designers[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[designers[page_choice_1].team].control == 2) {
            sprintf(text_m, load_text(0x1950), &team_names + 0x104);
        }
        else {
            sprintf(text_m, load_text(0x1950),
                &team_names +
                (unsigned int)teams[designers[page_choice_1].team].name * 0x14
                );
        }
        draw_text(text_m, x_9 + x_c + 5, 0x68, 0);
        sprintf(text_m, load_text(0x1953), (int)current_year);
        draw_text(text_m, the_x, 0x51, 6);
        sprintf(text_m, load_text(0x1953), current_year + 1);
        draw_text(text_m, x, 0x51, 6);
        draw_money("", designers[page_choice_1].salary,
            x_d + x_c + 5, 0x9c, 0);
        draw_number(designers[page_choice_1].contract_length, x_5 + x_c + 5, 0x9c, 0
            );
        draw_money("", designers[page_choice_1].race_bonus,
            x_7 + x_c + 6, 0xb5, 0);
        draw_money("", designers[page_choice_1].championship_bonus,
            x_7 + x_c + 6, 0xc9, 0);
        draw_text(morale_names[designers[page_choice_1].morale],
            x_8 + x_c + 5, 0x83, 0);
        if (teams[player_team].staff_talks[0][page_choice_1] == 3) {
            flag_2 = 1;
        }
        break;
    case 5:
        draw_number(engineers[page_subject].contract_length, x_5 + 5, 0x9c, 0);
        draw_money("", engineers[page_subject].race_bonus, x_7 + 5,
            0xb5, 0);
        draw_money("", engineers[page_subject].championship_bonus, x_7 + 5,
            0xc9, 0);
        draw_money("", engineers[page_subject].salary, x_d + 5,
            0x9c, 0);
        draw_number((int)engineers[page_subject].age, x_4 + 5, 0x83, 0);
        draw_text(ability_names[engineers[page_subject].ability], x_j + 5, 0x83, 0
            );
        draw_text(&engineer_names + engineers[page_subject].id * 0x14, x_b + 5, 0x75
            , 0);
        draw_text(morale_names[engineers[page_subject].morale],
            x_8 + 5, 0x83, 0);
        draw_text(load_text(0x1956), x_9 + 5, 0x68, 0);
        draw_number((int)engineers[page_choice_1].age, x_4 + x_c + 5, 0x83, 0
            );
        draw_text(ability_names[engineers[page_choice_1].ability],
            x_j + x_c + 5, 0x83, 0);
        text_4 = &engineer_names + engineers[page_choice_1].id * 0x14;
        draw_text(text_4, x_b + x_c + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            sprintf(text_m, load_text(0x1ff0),
                &team_names +
                (unsigned int)teams[engineers[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[engineers[page_choice_1].team].control == 2) {
            sprintf(text_m, load_text(0x1955), &team_names + 0x104);
        }
        else {
            sprintf(text_m, load_text(0x1955),
                &team_names +
                (unsigned int)teams[engineers[page_choice_1].team].name * 0x14
                );
        }
        draw_text(text_m, x_9 + x_c + 5, 0x68, 0);
        sprintf(text_m, load_text(0x1958), (int)current_year);
        draw_text(text_m, the_x, 0x51, 6);
        sprintf(text_m, load_text(0x1958), current_year + 1);
        draw_text(text_m, x, 0x51, 6);
        draw_money("", engineers[page_choice_1].salary,
            x_d + x_c + 5, 0x9c, 0);
        draw_number(engineers[page_choice_1].contract_length, x_5 + x_c + 5, 0x9c, 0
            );
        draw_money("", engineers[page_choice_1].race_bonus,
            x_7 + x_c + 5, 0xb5, 0);
        draw_money("", engineers[page_choice_1].championship_bonus,
            x_7 + x_c + 5, 0xc9, 0);
        draw_text(morale_names[engineers[page_choice_1].morale],
            x_8 + x_c + 5, 0x83, 0);
        if (teams[player_team].staff_talks[2][page_choice_1] == 3) {
            flag_2 = 1;
        }
        break;
    case 6:
        draw_number(mechanics[page_subject].contract_length, x_5 + 5, 0x9c, 0);
        draw_money("", mechanics[page_subject].race_bonus, x_7 + 5,
            0xb5, 0);
        draw_money("", mechanics[page_subject].championship_bonus, x_7 + 5,
            0xc9, 0);
        draw_money("", mechanics[page_subject].salary, x_d + 5,
            0x9c, 0);
        draw_text(morale_names[mechanics[page_subject].morale],
            x_8 + 5, 0x83, 0);
        draw_number((int)mechanics[page_subject].age, x_4 + 5, 0x83, 0);
        draw_text(ability_names[mechanics[page_subject].ability], x_j + 5, 0x83, 0
            );
        draw_text(&mechanic_names + mechanics[page_subject].id * 0x14, x_b + 5, 0x75
            , 0);
        draw_text(load_text(0x195b), x_9 + 5, 0x68, 0);
        draw_number((int)mechanics[page_choice_1].age, x_4 + x_c + 5, 0x83, 0
            );
        draw_text(ability_names[mechanics[page_choice_1].ability],
            x_j + x_c + 5, 0x83, 0);
        text_4 = &mechanic_names + mechanics[page_choice_1].id * 0x14;
        draw_text(text_4, x_b + x_c + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            sprintf(text_m, load_text(0x1ff1),
                &team_names +
                (unsigned int)teams[mechanics[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[mechanics[page_choice_1].team].control == 2) {
            sprintf(text_m, load_text(0x195a), &team_names + 0x104);
        }
        else {
            sprintf(text_m, load_text(0x195a),
                &team_names +
                (unsigned int)teams[mechanics[page_choice_1].team].name * 0x14
                );
        }
        draw_text(text_m, x_9 + x_c + 5, 0x68, 0);
        sprintf(text_m, load_text(0x195d), (int)current_year);
        draw_text(text_m, the_x, 0x51, 6);
        sprintf(text_m, load_text(0x195d), current_year + 1);
        draw_text(text_m, x, 0x51, 6);
        draw_money("", mechanics[page_choice_1].salary,
            x_d + x_c + 5, 0x9c, 0);
        draw_number(mechanics[page_choice_1].contract_length, x_5 + x_c + 5, 0x9c, 0
            );
        draw_money("", mechanics[page_choice_1].race_bonus,
            x_7 + x_c + 5, 0xb5, 0);
        draw_money("", mechanics[page_choice_1].championship_bonus,
            x_7 + x_c + 5, 0xc9, 0);
        draw_text(morale_names[mechanics[page_choice_1].morale],
            x_8 + x_c + 6, 0x83, 0);
        if (teams[player_team].staff_talks[1][page_choice_1] == 3) {
            flag_2 = 1;
        }
        break;
    case 7:
        draw_sponsorship_share_label();
        draw_sponsorship_share_label_2();
        draw_number(commercial_managers[page_subject].contract_length, x_5 + 5, 0x9c, 0);
        draw_text("%", draw_number(commercial_managers[page_subject].commission, x_7 + 5, 0xb5, 0) + 2, 0xb5, 0);
        draw_money("", commercial_managers[page_subject].salary, x_d + 5,
            0x9c, 0);
        draw_number((int)commercial_managers[page_subject].age, x_4 + 5, 0x83, 0);
        draw_text(ability_names[commercial_managers[page_subject].ability], x_j + 5, 0x83, 0
            );
        draw_text(&commercial_manager_names + commercial_managers[page_subject].id * 0x14, x_b + 5, 0x75
            , 0);
        draw_text(morale_names[commercial_managers[page_subject].morale],
            x_8 + 5, 0x83, 0);
        draw_text(load_text(0x1960), x_9 + 5, 0x68, 0);
        draw_number((int)commercial_managers[page_choice_1].age, x_4 + x_c + 5, 0x83, 0
            );
        draw_text(ability_names[commercial_managers[page_choice_1].ability],
            x_j + x_c + 5, 0x83, 0);
        text_4 = &commercial_manager_names + commercial_managers[page_choice_1].id * 0x14;
        draw_text(text_4, x_b + x_c + 5, 0x75, 0);
        if (page_choice_1 == 0x20) {
            sprintf(text_m, load_text(0x1ff2),
                &team_names +
                (unsigned int)teams[commercial_managers[page_choice_1].team].name * 0x14
                );
        }
        else if (teams[commercial_managers[page_choice_1].team].control == 2) {
            sprintf(text_m, load_text(0x195f), &team_names + 0x104);
        }
        else {
            sprintf(text_m, load_text(0x195f),
                &team_names +
                (unsigned int)teams[commercial_managers[page_choice_1].team].name * 0x14
                );
        }
        draw_text(text_m, x_9 + x_c + 5, 0x68, 0);
        sprintf(text_m, load_text(0x1962), (int)current_year);
        draw_text(text_m, the_x, 0x51, 6);
        sprintf(text_m, load_text(0x1962), current_year + 1);
        draw_text(text_m, x, 0x51, 6);
        draw_money("", commercial_managers[page_choice_1].salary,
            x_d + x_c + 5, 0x9c, 0);
        draw_number(commercial_managers[page_choice_1].contract_length, x_5 + x_c + 5, 0x9c, 0
            );
        draw_text("%", draw_number(commercial_managers[page_choice_1].commission, x_7 + x_c + 5, 0xb5, 0) + 2, 0xb5, 0);
        draw_text(morale_names[commercial_managers[page_choice_1].morale],
            x_8 + x_c + 5, 0x83, 0);
        restore_area(0x1cc, 0x14a, 0x96, 0x16);
        restore_area(0x1f0, 0x137, 0x24, 0x16);
        text_colour = 100;
        draw_text(load_text(0x1964), 499, 0x138, 0);
        draw_text(load_text(0x1965), 499, 0x149, 0);
        if (teams[player_team].staff_talks[3][page_choice_1] == 3) {
            flag_2 = 1;
        }
        break;
    }
    if (flag_2 == 1) {
        text_colour = 0xb;
        draw_text(load_text(0x1966), 0x41, 0xf4, 0);
        draw_text(load_text(0x1967), 0x41, 0x103, 0);
        disable_control(control_count - 1);
        control_count = offer_control_count - 5;
    }
    else {
        text_colour = 0xdc;
        x_3 = draw_text(load_text(0x1969), 0x1e, 0xf4, 0);
        text_colour = 0xb;
        draw_text(text_4, x_3 + 4, 0xf4, 0);
    }
}
