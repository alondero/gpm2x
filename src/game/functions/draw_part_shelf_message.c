/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045b1e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "team.h"
#include "window.h"
#include "part.h"

extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int panel_x;
extern int app_instance;
extern unsigned char fuel_tank_percentages[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int percentage_of_race(int percent);
int part_rating(int team, int component, int part);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();
int strcpy();

void draw_part_shelf_message(unsigned int line)
{
    int part_9;
    int val_j;
    int y;
    int score_a;
    unsigned char other_part_5[4];
    char *name_2;
    unsigned char unread_a;
    char unused_3[36];
    char text_2[40];

    y = 0x15c;
    fill_area(panel_x + 0x1e, 0x15d, 0x109, 0x10, 0x3f);
    draw_panel_text(load_text(0x1a4c), 0x14, 0x17f - panel_y, 0, 0xb);
    switch (line) {
    case 0:
        strcpy(text_2, load_text(0x1a4d));
        unread_a = 0;
        break;
    default:
        name_2 = (char *)part_name(page_choice_1, page_choice_2, page_choice_3, line - 2, other_part_5);
        if (*name_2 != '-') {
            part_9 = line - 2;
            line = (unsigned int)(unsigned char)*((char *)&teams[page_choice_1].part_owned[0][part_9] + page_choice_3 * 0x10);
            text_colour = 0xe0;
            val_j = parts[page_choice_3 * 0x10 + line].cost;
            if (val_j == 0) {
                draw_text(load_text(900), panel_x + 0x82, y, 0);
            }
            else {
                draw_money("", val_j, panel_x + 0x82, y, 0);
            }
            score_a = (int)parts[page_choice_3 * 0x10 + line].score;
            if (page_choice_3 == 10) {
                sprintf(text_2, load_text(0x26cd), percentage_of_race((unsigned char)fuel_tank_percentages[line]), score_a);
            }
            else {
                sprintf(text_2, load_text(0x1ae1), part_rating((int)player_team, page_choice_3, part_9), score_a);
            }
            draw_text(text_2, panel_x + 0xba, y, 0);
        }
        strcpy(text_2, part_name(page_choice_1, page_choice_2, page_choice_3, line, other_part_5));
    }
    text_colour = 0x19;
    draw_text(text_2, panel_x + 0x1e, y, 0);
    show_area(panel_x + 0x1e, y, 0x109, 0x14);
}
