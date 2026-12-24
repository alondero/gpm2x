/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00478860.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "team.h"

extern int page_choice_2;
extern unsigned char text_buffer[];
extern short player_team;
extern char text_colour;
extern int page_button_pictures;
extern int app_instance;
extern unsigned char * research_line_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int upper_case(unsigned char *text);
int draw_research_bar(int line, int role, unsigned char flags);
int draw_unallocated_research(int role, int redraw);
int sprintf();
int strcpy();

void draw_research_project_page(void)
{
    unsigned int this_progress;
    int i;
    int g;
    unsigned int line_needed;
    int the_line_done;
    char this_text[200];
    int k;
    unsigned int j;

    draw_page_background(0x14);
    strcpy(this_text, research_line_names[page_choice_2]);
    upper_case(this_text);
    text_colour = 0xb;
    g = draw_text(load_text(0x17ed), 0x28, 0x32, 4) + 10;
    draw_text(this_text, g, 0x32, 6);
    text_colour = 0xdc;
    if (teams[player_team].line_progress[page_choice_2] == 'd') {
        sprintf(this_text, load_text(0x26c5));
    }
    else {
        sprintf(this_text, load_text(0x26c2),
            teams[player_team].line_progress[page_choice_2] / 10 + 1);
    }
    draw_text(this_text, 0x28, 0x52, 0);
    draw_text(load_text(0x26c7), 0x82, 0xe1, 0);
    text_colour = 0xdc;
    draw_text(load_text(0x26c3), 0x82, 0x6e, 0);
    for (k = 0; k < 3; k = k + 1) {
        draw_research_bar(page_choice_2, k, 0);
        text_colour = 0xb;
        draw_text(load_text(k + 0x26bf), 0x28, k * 0x14 + 0x82, 0);
        if (teams[player_team].line_progress[page_choice_2] == 'd') {
            draw_centred_text(load_text(0x23a5), 0xb4, k * 0x14 + 0x83, 0);
        }
    }
    g = 0x82;
    i = 0xf2;
    for (k = 0; k < 3; k = k + 1, i = i + 0x14) {
        g = 0x82;
        text_colour = 0xb;
        draw_text(load_text(k + 0x26bf), 0x28, i + 2, 0);
        line_needed = ((unsigned int *)(&teams[player_team].line_needed[page_choice_2]))[k];
        the_line_done = ((int *)(&teams[player_team].line_done[page_choice_2]))[k];
        if (line_needed == 0) {
            this_progress = 0;
        }
        else {
            this_progress = (unsigned int)(the_line_done * 100) / line_needed;
        }
        this_progress = this_progress >= 100 ? 100 : this_progress;
        if (this_progress == 0) {
            draw_text(load_text(0x26c8), 0x82, i + 2, 0);
        }
        else if (this_progress <= 0) {
            draw_text(load_text(0x26c9), 0x82, i + 2, 0);
        }
        else {
            this_progress = this_progress / 10;
        }
        for (j = 0; (int)j < ((int)this_progress); j = j + 1) {
            if ((j & 1) != 0) {
                draw_picture(k + 1, g, i, 0x14, 0x14, page_button_pictures);
                g = g + 0x14;
            }
            else {
                draw_picture(k + 4, g, i, 0x14, 0x14, page_button_pictures);
            }
        }
    }
    draw_unallocated_research(0, 0);
    draw_unallocated_research(1, 0);
    draw_unallocated_research(2, 0);
}
