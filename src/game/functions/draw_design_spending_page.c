/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "team.h"

extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern unsigned char * research_line_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_research_bar(int line, int role, unsigned char flags);
int draw_department_split(int redraw);

void draw_design_spending_page(void)
{
    int j;
    int i;

    text_colour = 0xb;
    switch (page_choice_1) {
    case 0:
        draw_page_background(0x14);
        draw_text(load_text(0x17f2), 0x1e, 0x40, 6);
        text_colour = 0xdc;
        i = draw_text(load_text(0x17f3), 0x1e, 0x5a, 0);
        page_controls[1].picture = 0xf;
        page_controls[2].picture = 0x13;
        break;
    case 2:
        draw_page_background(0x15);
        draw_text(load_text(0x17f4), 0x1e, 0x40, 6);
        text_colour = 0xdc;
        i = draw_text(load_text(0x17f5), 0x1e, 0x5a, 0);
        page_controls[1].picture = 0x13;
        page_controls[2].picture = 0x11;
        break;
    case 1:
        draw_page_background(0x16);
        draw_text(load_text(0x17f6), 0x1e, 0x40, 6);
        text_colour = 0xdc;
        i = draw_text(load_text(0x17f7), 0x1e, 0x5a, 0);
        page_controls[1].picture = 0x11;
        page_controls[2].picture = 0xf;
        break;
    }
    page_controls[1].pressed_picture = page_controls[1].picture - 1;
    page_controls[2].pressed_picture = page_controls[2].picture - 1;
    draw_text(load_text(0x17f8), 0x1e, 0x6a, 0);
    draw_text(load_text(0x17f9), 0x1e, 0x7a, 0);
    for (j = 0; j < teams[player_team].line_share[page_choice_1].active_lines
        ; j = j + 1) {
        draw_research_bar(j, 0, 0);
        text_colour = 100;
        draw_text(research_line_names[j], 0x32, j * 0x14 + 0x82, 0);
        draw_picture(teams[player_team].line_progress[j] / 0xb, 0x1e,
            j * 0x14 + 0x7e, 0x10, 0x10, graphics_buffer);
    }
    draw_department_split(0);
}
