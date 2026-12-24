/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004def90.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_plain_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(int text, unsigned int x, unsigned int y, unsigned int font);
int driver_name_from_byte(int driver);
int draw_page_background(char background);
int points_in_season(int team, int season);
int sprintf();

void draw_achievement_page(void)
{
    int unused;
    int a;
    char text_9[8];
    unsigned char this_present;

    unused = 0;
    a = 0x8d;
    this_present = 1;
    draw_page_background(0x29);
    sprintf(text_9, "%d", page_choice_1 + 0x7cc);
    text_colour = 0xb;
    draw_text(load_text(0x3b08), 0x3c, 0x3c, 4);
    text_colour = 10;
    draw_text((int)text_9, 0xac, 0x7d, 9);
    text_colour = 0xe0;
    draw_text((int)text_9, 0xaa, 0x7b, 9);
    text_colour = 0xdc;
    draw_text(load_text(0x134), 0xf4, 0x79, 0);
    draw_text(load_text(0x135), 0x165, 0x79, 0);
    draw_text(load_text(0x136), 0x1d5, 0x79, 0);
    text_colour = 0xb;
    draw_text(driver_name_from_byte((int)teams[player_team].history[page_choice_1].seats[0].driver),
        0xf4, a, 0);
    draw_text(driver_name_from_byte((int)teams[player_team].history[page_choice_1].seats[1].driver),
        0x165, a, 0);
    if (teams[player_team].history[page_choice_1].seats[2].driver == 0xff) {
        draw_text(load_text(0x1036), 0x1d5, a, 0);
        this_present = 0;
    }
    else {
        draw_text(driver_name_from_byte((int)teams[player_team].history[page_choice_1].seats[2].driver),
            0x1d5, a, 0);
    }
    a = a + 0x10;
    draw_text(load_text(0x1037), 0x40, a, 0);
    draw_number((int)(short)teams[player_team].history[page_choice_1].seats[0].points, 0xf4, a, 0);
    draw_number((int)(short)teams[player_team].history[page_choice_1].seats[1].points, 0x165, a, 0);
    if (this_present != 0) {
        draw_number((int)(short)teams[player_team].history[page_choice_1].seats[2].points, 0x1d5, a, 0);
    }
    a = a + 0x10;
    draw_text(load_text(0x1038), 0x40, a, 0);
    draw_number((short)teams[player_team].history[page_choice_1].seats[0].position + 1, 0xf4, a, 0);
    draw_number((short)teams[player_team].history[page_choice_1].seats[1].position + 1, 0x165, a, 0);
    if (this_present != 0) {
        draw_number((short)teams[player_team].history[page_choice_1].seats[2].position + 1, 0x1d5, a, 0);
    }
    a = a + 0x10;
    draw_text(load_text(0x1039), 0x40, a, 0);
    draw_number((int)teams[player_team].history[page_choice_1].seats[0].wins, 0xf4, a, 0);
    draw_number((int)teams[player_team].history[page_choice_1].seats[1].wins, 0x165, a, 0);
    if (this_present != 0) {
        draw_number((int)teams[player_team].history[page_choice_1].seats[2].wins, 0x1d5, a, 0);
    }
    a = a + 0x20;
    draw_text(load_text(0x103a), 0x40, a, 0);
    draw_plain_number(points_in_season((int)player_team, page_choice_1), 0xf4, a, 0);
    a = a + 0x10;
    draw_text(load_text(0x103b), 0x40, a, 0);
    draw_number((short)teams[player_team].history[page_choice_1].position + 1, 0xf4, a, 0);
}
