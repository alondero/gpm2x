/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047ec10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "sponsor.h"
#include "team.h"

extern int page_choice_1;
extern int sponsor_order[];
extern char text_buffer[];
extern int control_pictures;
extern short player_team;
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern int interest_wanted[];
extern unsigned char * sponsor_names[];
extern unsigned char *country_names;
extern unsigned char * rating_bars[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
unsigned int sponsor_is_available(int team, unsigned int sponsor);
int draw_merchandising_time(int redraw);
int draw_sponsors_free_time(int redraw);
int draw_sponsor_time(int row, int redraw);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);

void draw_sponsors_time_page(void)
{
    int row_j;
    int i;
    int y;
    int interest;
    int this_top;
    int a;
    int p;

    row_j = 0;
    i = page_choice_1;
    draw_page_background(0xd);
    draw_merchandising_time(0);
    draw_sponsors_free_time(0);
    y = 0x87;
    text_colour = 0xdc;
    draw_text(load_text(0x1f41), 0x32, y, 0);
    draw_text(load_text(0x1f42), 0x8c, y, 0);
    draw_text(load_text(0x1f43), 0xdc, y, 0);
    draw_text(load_text(0x1f44), 0x13a, y, 0);
    draw_text(load_text(0x1f45), 500, y, 0);
    for (; (row_j < 10 && (i < 0x1a)); row_j = row_j + 1, i = i + 1) {
        draw_sponsor_time(row_j, 0);
        y = row_j * 0x14 + 0x9b;
        text_colour = 0xb;
        draw_text(sponsor_names[sponsor_order[i]], 0x32, y, 0);
        a = 0x89;
        this_top = row_j * 0x14 + 0x9c;
        for (p = 0; p < 5 - sponsors[sponsor_order[i]].wealth;
            p = p + 1) {
            draw_picture(0, a, this_top, 0x10, 0x10, control_pictures + 0xa500);
            a = a + 0xe;
        }
        draw_text((&country_names)
            [sponsors[sponsor_order[i]].country], 0xdc, y, 0);
        if (sponsor_is_available((int)player_team, sponsor_order[i], 0x10) != 0) {
            if (interest_wanted[sponsors[sponsor_order[i]].wealth] != 0) {
                interest = (int)((int)
                    (unsigned int)
                    ((unsigned int)teams[player_team].sponsor_interest[sponsor_order[i]] * 10) /
                    (int)
                    interest_wanted[sponsors[sponsor_order[i]].wealth]);
                interest = ((interest < 9 ? interest : 9) > 0) ?
                    (interest < 9 ? interest : 9) : 0;
            }
            else {
                interest = 9;
            }
        }
        else {
            interest = 0;
        }
        draw_text(rating_bars[interest], 0x1eb, row_j * 0x14 + 0x9d, 0);
    }
    text_colour = 0xb;
    draw_text_pair(load_text(0x3b3c), load_title(0x26a2), 0x1e, 0x40);
    text_colour = 0xdc;
    draw_text(load_text(0x1f46), 0x1e, 0x50, 0);
    draw_text(load_text(0x1f47), 0x1e, 0x60, 0);
    draw_text(load_text(0x1f48), 0x1e, 0x70, 0);
}
