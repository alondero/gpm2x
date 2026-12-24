/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ea070.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "rules.h"
#include "driver.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2[];
extern int page_choice_3[];
extern char team_names;
extern short race_index;
extern int sponsor_order[];
extern unsigned char text_buffer[];
extern char text_colour;
extern int app_instance;
extern short current_year;
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width();
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int sprintf();
int strcpy();

void draw_drivers_points_page(void)
{
    int same_6;
    int the_xconst;
    int the_position;
    char text_9[100];
    unsigned int driver_a;
    int season_race_2;
    int the_row;
    unsigned char this_temp;
    int this_dead;
    int f;
    int rowcount_2;

    rowcount_2 = 0;
    same_6 = 0;
    if (rules.races_in_season == 0x10) {
        draw_page_background(0x3b);
    }
    else {
        draw_page_background(0x53);
    }
    text_colour = 0xb;
    if (page_choice_1 == 0) {
        sprintf(text_9, load_text(0x1bbf), (int)current_year);
    }
    else {
        sprintf(text_9, load_text(0x1bc0), (int)current_year);
    }
    draw_aligned_text(text_9, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(text_9, 0x25, 0x35, 0xe0, 0, 0);
    the_xconst = 0x41;
    text_colour = 0xdc;
    draw_text(load_text(0x1b99), the_xconst, 100, 0);
    draw_text(load_text(0x1b9a), 0xc9, 100, 0);
    if (page_choice_1 == 0) {
        draw_centred_text(load_text(0x1bc1), 0x1b6, 0x5e, 0);
    }
    else {
        draw_centred_text(load_text(0x1bc2), 0x1b6, 0x5e, 0);
    }
    text_colour = 0xb;
    for (the_row = 1; the_row < (int)(rules.races_in_season + 1); the_row = the_row + 1) {
        sprintf(text_9, "%d", the_row);
        draw_text(text_9, (the_row * 0x10 + 0x137) - text_width(text_9, 0), 0x6a, 0);
    }
    for (the_row = page_choice_2[0]; (the_row < page_choice_2[0] + 0x10) && (page_choice_3[0] > the_row);
        the_row = the_row + 1) {
        driver_a = (unsigned int)(unsigned short)sponsor_order[the_row];
        the_position = (unsigned int)(unsigned short)((unsigned int)sponsor_order[the_row] >> 0x10);
        f = rowcount_2 * 0x10 + 0x78;
        if ((same_6 == 0) || (the_row == page_choice_2[0])) {
            sprintf(text_9, "%.2d.", the_position + 1);
        }
        else {
            strcpy(text_9, "==.");
        }
        same_6 = (unsigned int)(unsigned short)((unsigned int)sponsor_order[the_row + 1] >> 0x10) == the_position;
        if ((drivers[driver_a].team < 0xe) &&
            (teams[(unsigned int)drivers[driver_a].team].control == 1)) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        draw_text(text_9, the_xconst, f, 0);
        draw_text(driver_name(driver_a), the_xconst + 0x16, f, 0);
        draw_text(&team_names +
            (unsigned int)teams[(unsigned int)drivers[driver_a].team].name *
            0x14, 0xc9, f, 0);
        for (this_dead = 0, season_race_2 = 0; season_race_2 < (int)(unsigned int)rules.races_in_season; season_race_2 = season_race_2 + 1) {
            if ((int)race_index <= season_race_2) {
                strcpy(text_9, "--");
            }
            else {
                if (page_choice_1 == 0) {
                    this_temp = drivers[driver_a].race_points[season_race_2];
                }
                else {
                    this_temp = drivers[driver_a].result[season_race_2] + 1;
                }
                sprintf(text_9, "%d", (unsigned int)this_temp);
                this_temp = drivers[driver_a].result[season_race_2] + 1;
                if ((this_temp == 0) || (this_temp == 0x100)) {
                    strcpy(text_9, "R.");
                }
            }
            draw_text(text_9, (season_race_2 * 0x10 + 0x147) - text_width(text_9, 0), f, 0);
        }
        rowcount_2 = rowcount_2 + 1;
    }
}
