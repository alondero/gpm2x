/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2d40.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"

#include "team.h"

extern short page_context;
extern int page_choice_2;
extern short race_index;
extern unsigned char season_number;
extern unsigned char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int number, int x, int y, int font);
int draw_vertical_text(char *text, int x, int y, int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line();
int draw_page_background(char background);
int points_in_season(int team, int season);
int draw_3d_bar(int x, int y, int width, int height, int depth_x, int depth_y, int front_colour, int side_colour, int top_colour);
int sprintf();
int strcpy();

void draw_achievement_graph_page(void)
{
    unsigned int this_step;
    unsigned int scaledmax_4;
    unsigned int unread_h;
    unsigned int the_barheight;
    int the_unused;
    int season;
    int rowy_a;
    char text_j[92];
    unsigned int helper_2;
    int season_count_7;
    unsigned int maxval_6;
    int the_xbase;
    unsigned int the_widtharea;
    int the_ybase;
    unsigned int unread_8;

    the_xbase = 0x1e;
    season = 0;
    unread_h = 0;
    the_widtharea = 0x10e;
    the_ybase = 0x163;
    the_unused = 0x41;
    helper_2 = 0;
    maxval_6 = 0;
    draw_page_background(0x3e);
    text_colour = 0xb;
    draw_text(load_text(0x3b08), 0x3c, 0x2b, 4);
    season_count_7 = (unsigned int)season_number;
    if ((race_index == 0) && (page_context == 10)) {
        season_count_7 = season_count_7 + 1;
    }
    if (page_choice_2 == 0) {
        unread_8 = 0x10;
        rowy_a = the_ybase;
        text_colour = 0xb;
        for (season = 0x10; 0 < season; season = season - 1) {
            switch (season) {
            case 1:
                strcpy(text_j, load_text(0x105e));
                break;
            case 2:
                strcpy(text_j, load_text(0x105f));
                break;
            case 3:
                strcpy(text_j, load_text(0x1060));
                break;
            default:
                sprintf(text_j, load_text(0x1061), season);
                break;
            }
            draw_line(draw_text(text_j, the_xbase, rowy_a - 8, 0) + 2, rowy_a + 1, 0x3c, rowy_a + 1, 10);
            rowy_a = rowy_a - 0x10;
        }
    }
    else {
        for (season = 0; season < season_count_7; season = season + 1) {
            if ((int)maxval_6 < points_in_season((int)player_team, season)) {
                maxval_6 = points_in_season((int)player_team, season);
            }
        }
        unread_8 = maxval_6;
        if ((maxval_6 / 10) * 10 != maxval_6) {
            maxval_6 = ((maxval_6 / 10) + 1) * 10;
        }
        maxval_6 = maxval_6 / 10;
        if ((maxval_6 / 10) * 10 != maxval_6) {
            maxval_6 = ((maxval_6 / 10) + 1) * 10;
        }
        this_step = maxval_6 <= 1 ? 1 : maxval_6;
        scaledmax_4 = this_step * 10;
        rowy_a = the_ybase;
        the_widtharea = 0xfd;
        text_colour = 0xb;
        for (season = 0; season < 0xb; season = season + 1) {
            draw_line(draw_number(season * this_step, the_xbase, rowy_a - 8, 0) + 2, rowy_a + 1, the_xbase + 0x1e, rowy_a + 1, 10);
            rowy_a = rowy_a - 0x19;
        }
    }
    draw_line(the_xbase + 0x1e, the_ybase + 1, 0x23f, the_ybase + 1, 10);
    draw_line(the_xbase + 0x1e, the_ybase - the_widtharea, the_xbase + 0x1e, the_ybase + 1, 10);
    for (season = 0; season < season_count_7; season = season + 1) {
        if (page_choice_2 == 0) {
            the_barheight = (0xf - (short)teams[player_team].history[season].position) * 0x10;
        }
        else {
            helper_2 = points_in_season((int)player_team, season);
            the_barheight = (the_widtharea * helper_2) / scaledmax_4;
        }
        draw_3d_bar(season * 0x23 + 0x3c, the_ybase, 0x1e, -the_barheight, 8, 0xc, 0xdc, 0xca, 0xbc);
        sprintf(text_j, "%d", season + 0x7cc);
        draw_vertical_text(text_j, season * 0x23 + 0x43, 0x168, 0);
    }
    text_colour = 0xdc;
    draw_text(load_text(0x1062), 300, 400, 0);
    text_colour = 0xdc;
    if (page_choice_2 == 0) {
        draw_text(load_text(0x1063), 0x3c, 0x46, 0);
    }
    else {
        draw_text(load_text(0x1064), 0x3c, 0x46, 0);
    }
}
