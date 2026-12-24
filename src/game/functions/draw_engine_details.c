/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00451a80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "rules.h"
#include "engine.h"
#include "team.h"
#include "text.h"

extern char team_names;
extern int page_choice_2;
extern int page_subject;
extern int app_instance;
extern char engine_names;
extern char text_buffer[];
extern short race_index;
extern char text_colour;
extern short player_team;
extern char manufacturer_names;
extern unsigned char * rating_bars[];
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int redraw_number(unsigned int age, unsigned int x, unsigned int y, unsigned int width, unsigned int font);
int redraw_text(unsigned int text, int x, int y, unsigned int width, unsigned int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int count_engine_teams(unsigned int engine);
char * trim_name(char *name, char *trimmed);
int restore_area(int x, int y, int width, int height);
int draw_contract_details(int supplier, unsigned int text, unsigned int races);

void draw_engine_details(int redraw)
{
    int races_in_season;
    char bitmap[1024];
    int x;
    int other_team;
    int p;
    int this_icons;
    char trimmed_text[152];
    int this_count;

    this_icons = 0;
    text_colour = 0xb;
    p = 0x7e;
    redraw_text(&engine_names + engines[page_subject].name * 0x14, p, 0x69, 0x46, 0);
    x = draw_number((int)engines[page_subject].weight, p, 0xa5, 0);
    draw_text(load_text(0x23af), x + 3, 0xa5, 0);
    draw_number((int)engines[page_subject].horsepower, p, 0x91, 0);
    redraw_text(&manufacturer_names + engines[page_subject].manufacturer * 0x14, p, 0x7d, 100, 0
        );
    redraw_number((int)engines[page_subject].age, p, 0xb9, 0x28, 0);
    this_count = 0;
    for (other_team = 0; other_team < 0xd; other_team = other_team + 1) {
        if ((teams[other_team].engine == page_subject) &&
            (teams[other_team].control != 2)) {
            if (other_team != page_choice_2) {
                this_count = this_count + 1;
                redraw_text(&team_names + (unsigned int)teams[other_team].name * 0x14, 0x11d,
                    this_icons++ * 0xf + 0x69, 100, 0);
            }
        }
    }
    if (this_count == 0) {
        redraw_text(" ------", 0x11d, 0x69, 100, 0);
    }
    draw_text(rating_bars[engines[page_subject].quality], 0xfa, 0xb9, 0)
        ;
    x = 0xaa;
    trim_name(&manufacturer_names + engines[page_subject].manufacturer * 0x14, trimmed_text);
    if (0 <= page_choice_2) {
        load_file_block("compicon.edy", bitmap, 0x400,
            teams[page_choice_2].logo);
        if (teams[page_choice_2].control != 2) {
            text_colour = 10;
            text_colour = 0xe0;
        }
        if (count_engine_teams(teams[page_choice_2].engine) != 0) {
            trim_name(&manufacturer_names +
                engines[(unsigned int)teams[page_choice_2].engine].manufacturer *
                0x14, trimmed_text);
        }
    }
    restore_area(0x1e, 0x148, 200, 0x3c);
    if (teams[player_team].engine == page_subject) {
        races_in_season = (unsigned int)rules.races_in_season - (int)race_index;
        if ((unsigned int)teams[player_team].engine ==
            (unsigned int)teams[player_team].engine_races_left) {
            if (teams[player_team].engine_races_left != 16) {
                races_in_season = races_in_season + (teams[player_team].engine_seasons - 1) * 0x10;
            }
        }
        if (teams[player_team].engine_seasons == 0) {
            draw_contract_details(0xffffffff,
                &manufacturer_names + (unsigned int)teams[player_team].engine * 0x14,
                races_in_season);
        }
        else {
            draw_contract_details(0, &manufacturer_names + (unsigned int)teams[player_team].engine * 0x14,
                races_in_season);
        }
        show_area(0x1e, 0x148, 200, 0x3c);
    }
    if (redraw != 0) {
        show_area(0x9b, 0x50, 0xfa, 300);
    }
}
