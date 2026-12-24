/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00462a80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned short current_year;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_designers_split(int redraw);
int sprintf();

void draw_car_design_page(void)
{
    char this_text [100];
    int design_year;

    design_year = (short)current_year + 1;
    draw_page_background(0x43);
    if (teams[player_team].chassis_year < current_year) {
        design_year = design_year - 1;
    }
    text_colour = 0xdc;
    sprintf(this_text, load_text(0x1d7e), design_year);
    draw_text(this_text, 0x14, 0x37, 6);
    text_colour = 0xb;
    sprintf(this_text, load_text(0x1d7f), design_year);
    draw_text(this_text, 0x14, 0x47, 0);
    sprintf(this_text, load_text(0x1d81), design_year,
        ((int)teams[player_team].chassis_percent < 100 ? (int)teams[player_team].chassis_percent : 100) > 0 ?
        ((int)teams[player_team].chassis_percent < 100 ? (int)teams[player_team].chassis_percent : 100) : 0);
    draw_text(this_text, 0x14, 0x92, 0);
    draw_designers_split(0);
}
