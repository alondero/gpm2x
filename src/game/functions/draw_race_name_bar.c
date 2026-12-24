/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a1450.

#include "team.h"

extern short race_team;
extern short race_view_on;
extern short race_seat;
extern char team_names;
extern unsigned char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int fill_area(int x, int y, int width, int height, int colour);
int find_driver(unsigned int team, unsigned int seat);
int draw_lap_time_bar(void);
int sprintf();

void draw_race_name_bar(void)
{
    int driver;
    char text [92];

    driver = find_driver((int)race_team, (int)race_seat) - 1;
    if (race_view_on == 0) {
    }
    else {
        fill_area(0x1a, 6, 0x82, 0xe, 0xe);
        fill_area(0xa6, 6, 0x7f, 0xe, 0xb9);
        text_colour = 0xdc;
        sprintf(text, "%s", driver_name(driver));
        draw_text(text, 0x1c, 5, 0);
        draw_text(&team_names + (unsigned int)teams[race_team].name * 0x14, 0xa8, 5, 0);
        draw_lap_time_bar();
    }
}
