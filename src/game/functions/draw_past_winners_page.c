/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ea8e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern unsigned int page_choice_1;
extern unsigned char team_names;
extern unsigned char season_number;
extern unsigned char driver_names;
extern unsigned char invented_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char past_winning_teams[];
extern unsigned char past_winning_drivers[];
extern unsigned char past_winning_driver_teams[];
int draw_text(int text, int x, int y, int font);
int draw_page_background(char background);
int winning_team_points(int place);
int winning_driver_points(int place);
int dim_control(int control, int redraw);
int sprintf();

void draw_past_winners_page(void)
{
    int the_bytevalue;
    int i;
    int this_index;
    int the_rows;
    char this_text[152];

    this_index = page_choice_1;
    i = 0x6a;
    the_rows = 0;
    draw_page_background(0x3c);
    text_colour = 0xdc;
    draw_text(load_text(0x1bc3), 0x43, 0x59, 0);
    draw_text(load_text(0x102f), 0x6b, 0x59, 0);
    draw_text(load_text(0x1bc4), 0xf0, 0x59, 0);
    draw_text(load_text(0x102e), 0x106, 0x59, 0);
    draw_text(load_text(0x1bc5), 0x1ab, 0x59, 0);
    draw_text(load_text(0x1bc4), 0x22f, 0x59, 0);
    while ((int)(unsigned int)season_number > this_index && the_rows < 0x10) {
        the_bytevalue = (unsigned int)(unsigned char)past_winning_teams[this_index];
        if ((unsigned int)teams[the_bytevalue].control == 1) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        sprintf(this_text, "%d", this_index + 0x7cc);
        draw_text((int)this_text, 0x43, i, 0);
        sprintf(this_text, "%s", (int)(&team_names + the_bytevalue * 0x14));
        draw_text((int)this_text, 0x6b, i, 0);
        sprintf(this_text, "%d", winning_team_points(this_index));
        draw_text((int)this_text, 0xee, i, 0);
        the_bytevalue = (unsigned int)(unsigned char)past_winning_driver_teams[this_index];
        if ((unsigned int)teams[the_bytevalue].control == 1) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        sprintf(this_text, "%s", ((char)past_winning_drivers[this_index] >= 0 ? (int)(&driver_names + (char)past_winning_drivers[this_index] * 0x15) : (int)(&invented_names + (-(char)past_winning_drivers[this_index] - 1) * 0x14)));
        draw_text((int)this_text, 0x106, i, 0);
        sprintf(this_text, "%s", (int)(&team_names + the_bytevalue * 0x14));
        draw_text((int)this_text, 0x1ab, i, 0);
        sprintf(this_text, "%d", winning_driver_points(this_index));
        draw_text((int)this_text, 0x22d, i, 0);
        i = i + 0x10;
        this_index = this_index + 1;
        the_rows = the_rows + 1;
    }
    if ((int)(unsigned int)season_number >= 0x10 && (int)(unsigned int)season_number - 1 <= this_index) {
        dim_control(2, 0);
    }
}
