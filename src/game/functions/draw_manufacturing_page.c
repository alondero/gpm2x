/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00461b80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern unsigned char * component_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_engineers_split(int redraw);
int draw_engineers_free_time(int redraw);
int draw_manufacturing_row(int row, int redraw);

void draw_manufacturing_page(void)
{
    int this_page_choice_1;
    int row_number;
    int i;
    int page_choice_2_4;
    int row_k;

    this_page_choice_1 = page_choice_1;
    page_choice_2_4 = page_choice_2;
    row_k = 0;
    if (page_choice_1 == 0) {
        draw_page_background(0x45);
    }
    else {
        draw_page_background(0x41);
    }
    text_colour = 0xb;
    i = draw_text(load_text(0x3b0d), 0x1e, 0x41, 4);
    draw_text(load_text(0x1d66), i + 8, 0x41, 6);
    for (row_number = 0; row_number < page_choice_2_4; row_number = row_number + 1, this_page_choice_1 = this_page_choice_1 + 1) {
        if ((((this_page_choice_1 != 8) && (this_page_choice_1 != 9)) && (this_page_choice_1 != 10)) && (this_page_choice_1 != 0x10)) {
            draw_manufacturing_row(row_k, 0);
            text_colour = 100;
            draw_text(component_names[this_page_choice_1], 0x32, row_k * 0x14 + 0x91, 0);
            draw_picture(min(teams[player_team].part_stage[this_page_choice_1], 9), 0x1e, row_k * 0x14 + 0x8f, 0x10, 0x10, graphics_buffer);
            row_k = row_k + 1;
        }
    }
    text_colour = 0xdc;
    draw_text(load_text(0x1d63), 0x1e, 0x55, 0);
    draw_text(load_text(0x1d64), 0x1e, 0x65, 0);
    draw_text(load_text(0x1d65), 0x1e, 0x75, 0);
    draw_engineers_split(0);
    draw_engineers_free_time(0);
}
