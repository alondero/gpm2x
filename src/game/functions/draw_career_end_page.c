/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ce860.

#include "network_state.h"
#include "text.h"
#include "team.h"

extern int page_choice_2;
extern int page_choice_3;
extern char team_names[];
extern short race_index;
extern unsigned char season_number;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern short current_year;
extern char race_days[];
extern char race_months[];
extern int draw_number();
extern int draw_text();
extern int draw_page_background();
extern int upper_case();
extern int load_page_picture();
extern int fill_area();
extern int date_text();
extern int draw_wrapped_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_career_end_page(void)
{
    char text_9[300];
    int the_day;
    char other_name[32];
    int b = 0x189;
    int c = 0x101;
    int x_2 = 0x21c;
    int team_4;
    int d = 0;
    int the_team_6[4] = {0, 0, 0, 0};
    int this_month_6;

    draw_page_background(0x36);
    text_colour = 0xa;
    switch (page_choice_3) {
    case 0x39:
        d = teams[page_choice_2].livery + 0x41;
        sprintf((int)other_name, "news\\13%c%c.pcx", d, d);
        d = 0;
        for (team_4 = 0; network.players > team_4; team_4++) {
            if (teams[team_4].control == 5) {
                the_team_6[d] = team_4;
                d++;
            }
        }
        sprintf((int)text_9, load_text(d + 0x3ba8), (int)(team_names + teams[page_choice_2].name * 0x14), (int)(team_names + teams[the_team_6[0]].name * 0x14), (int)(team_names + teams[the_team_6[1]].name * 0x14), (int)(team_names + teams[the_team_6[2]].name * 0x14), (int)(team_names + teams[the_team_6[3]].name * 0x14));
        break;
    case 0x16:
        d = teams[page_choice_2].livery + 0x41;
        sprintf((int)other_name, "news\\13%c%c.pcx", d, d);
        sprintf((int)text_9, "%s %s", (int)(team_names + teams[page_choice_2].name * 0x14), load_text(0x22cb));
        break;
    case 0x18:
        sprintf((int)text_9, "%s %s", (int)(team_names + teams[page_choice_2].name * 0x14), load_text(0x22cc));
        d = teams[page_choice_2].livery + 0x41;
        sprintf((int)other_name, "news\\13%c%c.pcx", d, d);
        break;
    case 0x19:
        sprintf((int)other_name, "news\\leaves%c.pcx", teams[page_choice_2].livery + 0x41);
        sprintf((int)text_9, "%s %s", (int)(team_names + teams[page_choice_2].name * 0x14), load_text(0x22cd));
        break;
    default:
        sprintf((int)text_9, "%s %s", (int)(team_names + teams[page_choice_2].name * 0x14), load_text(0x22ce));
        sprintf((int)other_name, "news\\leaves%c.pcx", teams[page_choice_2].livery + 0x41);
        break;
    }
    upper_case((int)text_9);
    draw_wrapped_text((int)text_9, 0x141, 0x118, 0xa, 0xa, 0x24e);
    load_page_picture((int)other_name, 0x1a, 0x40, 0x24e, 0xc8, 0x27);
    fill_area(0x19, 0x162, 0x1a4, 0x40, 0xb);
    b = 0x1e;
    x_2 = 0xc8;
    text_colour = 0xa;
    draw_text(load_text(0x3b83), b, 0x151, 0);
    for (d = 0; d < 6; d++) {
        if (d == 3) {
            b = 0xe6;
            x_2 = 0x190;
        }
        c = (d % 3 << 4) + 0x165;
        draw_text(load_text(d + 0x8c), b, c, 0);
        switch (d) {
        case 0:
            draw_number(season_number, x_2, c, 0);
            break;
        case 1:
            draw_number(teams[page_choice_2].championships, x_2, c, 0);
            break;
        case 2:
            draw_number(teams[page_choice_2].races, x_2, c, 0);
            break;
        case 3:
            draw_number(teams[page_choice_2].wins, x_2, c, 0);
            break;
        case 4:
            draw_number(teams[page_choice_2].poles, x_2, c, 0);
            break;
        case 5:
            draw_number(teams[page_choice_2].total_points, x_2, c, 0);
            break;
        }
    }
    the_day = *(unsigned char *)(race_days + race_index) - 3;
    this_month_6 = *(unsigned char *)(race_months + race_index);
    if (the_day < 0) {
        the_day += 0x1f;
        this_month_6--;
    }
    date_text((int)text_9, the_day, this_month_6, current_year);
    draw_text((int)text_9, 0x19, 0x1b6, 7);
}
