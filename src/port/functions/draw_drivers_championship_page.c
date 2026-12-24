/* Replaces src/game/functions/draw_drivers_championship_page.c.
 *
 * Changed: the original reads the local variable same_high_4 before it has a value. It starts as 0 here: no driver
 * is level with the first one.
 */
#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "driver.h"
#include "team.h"

extern unsigned int sponsor_order[];
extern unsigned int app_instance;
extern short current_year;
extern short race_index;
extern unsigned char text_buffer[];
extern unsigned int scratch_buffer;
extern unsigned char team_names;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char text_colour;
int draw_text();
int draw_centred_text();
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int load_helmet(unsigned int driver);
int sprintf();
int strcpy();

void draw_drivers_championship_page(void)
{
    unsigned int same_high_4 = 0;
    unsigned int the_driver;
    int i;
    int driver;
    int index_3;
    unsigned int high_3;
    int the_limit;
    char the_text[100];
    int j;

    index_3 = 0;
    driver = 0;
    draw_page_background(0x23);
    text_colour = 0xb;
    sprintf(the_text, load_text(0x1bbc), (int)current_year);
    draw_aligned_text(the_text, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(the_text, 0x25, 0x35, 0xe0, 0, 0);
    text_colour = 0xdc;
    draw_text(load_text(0x1b99), 0xac, 100, 0);
    draw_text(load_text(0x1b9a), 0x14f, 100, 0);
    draw_text(load_text(0x1197), 0x1b8, 100, 0);
    text_colour = 0xb;
    the_limit = page_choice_3 <= page_choice_2 + 0x10 ? page_choice_3 : page_choice_2 + 0x10;
    for (index_3 = page_choice_2; index_3 < the_limit; index_3 = index_3 + 1) {
        the_driver = (unsigned int)(unsigned short)sponsor_order[index_3];
        high_3 = (unsigned int)(unsigned short)(sponsor_order[index_3] >> 0x10);
        i = 0xac;
        j = driver * 0x10 + 0x74;
        if ((same_high_4 == 0) || (page_choice_2 == index_3)) {
            sprintf(the_text, "%.2d.", high_3 + 1);
        }
        else {
            strcpy(the_text, "==.");
        }
        same_high_4 = (unsigned int)((unsigned int)(unsigned short)(sponsor_order[index_3 + 1] >> 0x10) == high_3);
        if ((drivers[the_driver].team < 0xe) &&
            (teams[(unsigned int)drivers[the_driver].team].control == 1)) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        draw_text(the_text, i, j, 0);
        draw_text(driver_name(the_driver), 0xc3, j, 0);
        if (drivers[the_driver].team == 14) {
            draw_text(load_text(0x22f9), 0x14f, j, 0);
        }
        else {
            draw_text(&team_names +
                (unsigned int)teams[(unsigned int)drivers[the_driver].team].name
                * 0x14, 0x14f, j, 0);
        }
        sprintf(the_text, "%d", (unsigned int)drivers[the_driver].season_points);
        draw_text(the_text, 0x1c2, j, 0);
        driver = driver + 1;
    }
    if (race_index != 0) {
        the_driver = (unsigned int)(unsigned short)sponsor_order[0];
        driver = the_driver;
        load_helmet(the_driver);
        draw_picture(0, 0x48, 0x8c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        draw_centred_text(load_text(0x2770), 0x66, 0xd2, 3);
        draw_centred_text(driver_name(the_driver), 0x66, 0xe6, 0);
        the_driver = (unsigned int)(unsigned short)sponsor_order[1];
        load_helmet(the_driver);
        draw_picture(0, 0x204, 0x8c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        if (drivers[driver].season_points == drivers[the_driver].season_points) {
            draw_centred_text(load_text(0x277f), 0x224, 0xd2, 3);
        }
        else {
            draw_centred_text(load_text(0x2771), 0x224, 0xd2, 3);
        }
        draw_centred_text(driver_name(the_driver), 0x224, 0xe6, 0);
    }
}
