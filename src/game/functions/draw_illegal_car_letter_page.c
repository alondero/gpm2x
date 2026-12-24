/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004259c0.

#include "text.h"
#include "event.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned char event_index;
extern int page_choice_1;
extern char mechanic_names[];
extern char team_names[];
extern char engineer_names[];
extern char designer_names[];
extern char commercial_manager_names[];
extern int offered_driver;
extern int letter_subject;
extern int illegal_letter_number;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char staff_kind;
extern int app_instance;
extern int manager_names[];
extern char component_names[];
extern int research_line_names[];
extern int draw_text();
extern int driver_name();
extern int draw_page_background();
extern int draw_coloured_panel_text();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int find_driver();
extern int trim_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();
extern int strcpy();

void draw_illegal_car_letter_page(void)
{
    int illegal_parts;
    char trimmed_5[132];
    int the_person;
    int c;
    int other_name;
    int a;
    int morale_j;
    int p;
    char letter_text_6[300];
    int text_9;
    int driver_a;
    int this_count;
    char trimmed_2[132];

    a = 0x5f;
    this_count = 0;
    draw_page_background(0x20);
    text_colour = 0xb;
    sprintf((int)letter_text_6, load_text(0x1996), manager_names[teams[player_team].manager]);
    draw_text((int)letter_text_6, 0x91, 0x5e, 0);
    a += 0xf;
    switch (illegal_letter_number) {
    case 0xa:
        driver_a = find_driver(player_team, events[event_index].values[1]) - 1;
        trim_name(driver_name(driver_a), (int)trimmed_5);
        sprintf((int)letter_text_6, load_text(0x1997), (int)trimmed_5);
        a += 0xf;
        draw_text((int)letter_text_6, 0x91, a, 0);
        a += 0xf;
        draw_text(load_text(0x1998), 0x91, a, 0);
        illegal_parts = events[event_index].values[2];
        for (c = 0; c < 0x1c && a < 0x104 && this_count < 3; c++) {
            p = 0x91;
            if ((illegal_parts & 1 << (char)c) != 0) {
                if (c < 9) {
                    a += 0xf;
                    draw_text(research_line_names[c], p, a, 0);
                }
                else {
                    a += 0xf;
                    draw_text(((int *)component_names)[c - 9], p, a, 0);
                }
                this_count++;
            }
        }
        if (c != 0x1c) {
            a += 0xf;
            draw_text(load_text(0x1999), 0x91, a, 0);
        }
        else {
            if ((illegal_parts & 1 << (char)c) != 0) {
                a += 0xf;
                draw_text(load_text(0x199a), 0x91, a, 0);
                a += 0xf;
                draw_text(load_text(0x199b), 0x91, a, 0);
            }
        }
        a += 0xf;
        draw_text(load_text(0x199c), 0x91, a, 0);
        a += 0xa;
        a += 0xf;
        draw_text(load_text(0x199d), 0x91, a, 0);
        a += 0xf;
        draw_coloured_panel_text((int)(mechanic_names + mechanics[find_mechanic(player_team)].id * 0x14), 0xb9, a, 0xb);
        a += 0xf;
        draw_text((int)(mechanic_names + mechanics[find_mechanic(player_team)].id * 0x14), 0xb9, a, 0);
        return;
    case 0x48:
    case 0x4c:
        strcpy((int)letter_text_6, load_text(0x199e));
        if (staff_kind == 8) {
            text_9 = manager_names[teams[drivers[letter_subject].team].manager];
        }
        else {
            text_9 = manager_names[teams[letter_subject].manager];
        }
        sprintf(strchr((int)letter_text_6, 0), " %s", text_9);
        trim_name((int)letter_text_6, (int)letter_text_6);
        if (staff_kind == 8) {
            sprintf(strchr((int)letter_text_6, 0), load_text(0x199f), (int)(team_names + teams[drivers[letter_subject].team].name * 0x14));
        }
        else {
            sprintf(strchr((int)letter_text_6, 0), load_text(0x199f), (int)(team_names + teams[letter_subject].name * 0x14));
        }
        trim_name((int)letter_text_6, (int)letter_text_6);
        a += 0xf;
        draw_text((int)letter_text_6, 0x91, a, 0);
        switch (staff_kind) {
        case 4:
            other_name = (int)(designer_names + designers[letter_subject].id * 0x14);
            break;
        case 5:
            other_name = (int)(engineer_names + engineers[letter_subject].id * 0x14);
            break;
        case 6:
            other_name = (int)(mechanic_names + mechanics[letter_subject].id * 0x14);
            break;
        case 7:
            other_name = (int)(commercial_manager_names + commercial_managers[letter_subject].id * 0x14);
            break;
        case 8:
            other_name = driver_name(letter_subject);
            break;
        }
        trim_name(other_name, (int)trimmed_2);
        sprintf((int)letter_text_6, load_text(0x19a0), (int)trimmed_2);
        a += 0xf;
        draw_text((int)letter_text_6, 0x91, a, 0);
        a += 0xf;
        draw_text(load_text(0x19a1), 0x91, a, 0);
        a += 0x1e;
        draw_text(load_text(0x19a2), 0x91, a, 0);
        a += 0xf;
        draw_coloured_panel_text(text_9, 0x91, a, 0xb);
        a += 0xf;
        draw_text(text_9, 0x91, a, 0);
        return;
    case 0x4a:
        sprintf((int)letter_text_6, load_text(0x2437), drivers[offered_driver].contract_races_left);
        a += 0x1e;
        draw_text((int)letter_text_6, 0x91, a, 0);
        a += 0x37;
        draw_coloured_panel_text(driver_name(offered_driver), 0x91, a, 0xb);
        a += 0xf;
        draw_text(driver_name(offered_driver), 0x91, a, 0);
        return;
    case 0x49:
        sprintf((int)letter_text_6, load_text(0x2436), drivers[offered_driver].contract_races_left, driver_name(offered_driver));
        a += 0x1e;
        draw_text((int)letter_text_6, 0x91, a, 0);
        text_9 = manager_names[teams[drivers[offered_driver].team].manager];
        a += 0x2d;
        draw_coloured_panel_text(text_9, 0x91, a, 0xb);
        a += 0xf;
        draw_text(text_9, 0x91, a, 0);
        return;
    case 0x47:
        a += 0xf;
        draw_text(load_text(0x19a3), 0x91, a, 0);
        switch (staff_kind) {
        case 4:
            the_person = find_designer(player_team);
            other_name = (int)(designer_names + designers[the_person].id * 0x14);
            morale_j = designers[the_person].morale;
            break;
        case 5:
            the_person = find_engineer(player_team);
            other_name = (int)(engineer_names + engineers[the_person].id * 0x14);
            morale_j = engineers[the_person].morale;
            break;
        case 6:
            the_person = find_mechanic(player_team);
            other_name = (int)(mechanic_names + mechanics[the_person].id * 0x14);
            morale_j = mechanics[the_person].morale;
            break;
        case 7:
            the_person = find_commercial_manager(player_team);
            other_name = (int)(commercial_manager_names + commercial_managers[the_person].id * 0x14);
            morale_j = commercial_managers[the_person].morale;
            break;
        case 8:
            other_name = driver_name(page_choice_1);
            morale_j = drivers[page_choice_1].morale;
            break;
        }
        a += 0xf;
        draw_text(load_text(morale_j * 2 + 0x226), 0x91, a, 0);
        a += 0xf;
        draw_text(load_text(morale_j * 2 + 0x227), 0x91, a, 0);
        a += 0x2d;
        draw_text(load_text(0x19a2), 0x91, a, 0);
        a += 0xf;
        draw_coloured_panel_text(other_name, 0xb9, a, 0xb);
        a += 0xf;
        draw_text(other_name, 0x91, a, 0);
        a += 0xf;
        switch (staff_kind) {
        case 8:
            draw_text(load_text(0x19a4), 0x91, a, 0);
            break;
        default:
            draw_text(load_text(4 - staff_kind + 0x12c), draw_text("ex-", 0x91, a, 0), a, 0);
            break;
        }
        return;
    }
}
