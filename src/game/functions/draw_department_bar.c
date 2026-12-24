/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004555d0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"
#include "team.h"

extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width(int text, unsigned int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int strcpy();

void draw_department_bar(int department, int x, int y, int redraw, int label)
{
    int the_saved;
    char the_text[20];

    the_saved = (int)text_colour;
    text_colour = 0xb;
    if (label != 0) {
        strcpy(the_text, load_text(0x3b05));
        draw_text(the_text, x - (text_width(the_text, 0) + 0x19), y + 3, 0);
    }
    if (player_team == page_choice_1) {
        switch (department) {
        case 0:
            draw_bar(x + 2, y + 1, 0x50, 0x10,
                teams[player_team].design.available,
                teams[player_team].design.capacity, 4);
            break;
        case 1:
            draw_bar(x + 2, y + 1, 0x50, 0x10,
                teams[player_team].engineering.available,
                teams[player_team].engineering.capacity, 4);
            break;
        case 2:
            draw_bar(x + 2, y + 1, 0x50, 0x10,
                teams[player_team].mechanics.available,
                teams[player_team].mechanics.capacity, 4);
            break;
        }
    }
    else {
        draw_bar(x + 2, y + 1, 0x50, 0x10, 100, 100, 4);
        draw_centred_text("???", x + 0x2d, y + 3, 0);
    }
    if (redraw != 0) {
        show_area(x, y, 0x55, 0x21);
    }
    text_colour = (unsigned char)the_saved;
}
