/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00456520.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "part.h"
#include "text.h"
#include "rules.h"
#include "window.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern char text_buffer[];
extern int page_choice_1;
extern short player_team;
extern char fuel_tank_percentages[];
extern unsigned int panel_y;
extern int panel_x;
extern int page_choice_3;
extern int app_instance;
extern int page_choice_2;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int percentage_of_race(int percent);
int part_rating(int team, int component, int part);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();
int strcpy();

void draw_internal_part_row(int part, int redraw)
{
    unsigned int name_number_l;
    int rating;
    unsigned int the_colour;
    char text_9[40];
    int table_value_2;
    char this_text[40];
    unsigned int part_index;
    char *this_name;

    if (redraw != 0) {
        shade_area(panel_x + 0x14, part * 0x12 + 0x32 + panel_y, 0x118, 0x12, 0x700);
    }
    name_number_l = teams[player_team].part_owned[page_choice_3][part];
    if (name_number_l != 0x10) {
        this_name = (char *)part_name(page_choice_1, page_choice_2, page_choice_3, name_number_l, &part_index);
        if (*this_name != '-') {
            table_value_2 = parts[page_choice_3 * 0x10 + name_number_l].cost;
            if (table_value_2 == 0) {
                strcpy(this_text, (char *)load_text(900));
            }
            else {
                strcpy(this_text, (char *)prefixed_money_text("", table_value_2));
            }
            if (rules.newest_legal_part[page_choice_3] < part) {
                the_colour = 100;
            }
            else {
                the_colour = 0xb;
            }
            if (name_number_l == part_index) {
                the_colour = 0xdc;
            }
            draw_panel_text(this_name, 0x14, part * 0x12 + 0x32, 0, the_colour);
            if (page_choice_3 == 10) {
                sprintf(text_9, (char *)load_text(0x385), (int)parts[page_choice_3 * 0x10 + name_number_l].score);
                draw_panel_text(text_9, 0xe6, part * 0x12 + 0x32, 0, the_colour);
                draw_panel_text(this_text, 0x6e, part * 0x12 + 0x32, 0, the_colour);
                sprintf(text_9, (char *)load_text(0x12e0), percentage_of_race((unsigned int)(unsigned char)fuel_tank_percentages[part]));
                draw_panel_text(text_9, 0xaa, part * 0x12 + 0x32, 0, the_colour);
            }
            else {
                sprintf(text_9, (char *)load_text(0x385), (int)parts[page_choice_3 * 0x10 + name_number_l].score);
                draw_panel_text(text_9, 0x104, part * 0x12 + 0x32, 0, the_colour);
                draw_panel_text(this_text, 0x82, part * 0x12 + 0x32, 0, the_colour);
                rating = part_rating(page_choice_1, page_choice_3, part);
                sprintf(text_9, "%d %%", rating);
                draw_panel_text(text_9, 200, part * 0x12 + 0x32, 0, the_colour);
            }
        }
    }
    if (redraw != 0) {
        show_area(panel_x + 0x14, part * 0x12 + 0x32 + panel_y, 0x118, 0x12);
    }
}
