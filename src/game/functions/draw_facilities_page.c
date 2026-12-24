/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00460350.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned int facility_build_costs[];
extern unsigned int facility_sale_values[];
extern unsigned int facility_running_costs[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);

void draw_facilities_page(void)
{
    int facility;
    int state_3;
    int b;
    int x_2;
    int the_xbase[6];
    int the_ybase[6];
    UINT the_id;

    facility = 0;
    the_id = 0x1cca;
    the_ybase[0] = 0x220;
    the_ybase[1] = 0x1d5;
    the_ybase[2] = 0x1d0;
    the_ybase[3] = 0x1cc;
    the_ybase[4] = 0x213;
    the_ybase[5] = 0x21f;
    the_xbase[0] = 0x95;
    the_xbase[1] = 0xd9;
    the_xbase[2] = 0x89;
    the_xbase[3] = 0x122;
    the_xbase[4] = 0x14c;
    the_xbase[5] = 0x55;
    draw_page_background(0x42);
    text_colour = 0xb;
    x_2 = draw_text(load_text(0x3b0d), 0x1e, 0x35, 4);
    draw_text(load_text(0x1cd4), x_2 + 8, 0x35, 6);
    b = 0x38;
    text_colour = 0xdc;
    draw_centred_text(load_text(0x1f0f), 0x10b, b, 0);
    draw_centred_text(load_text(0x1f10), 0x14f, b, 0);
    draw_centred_text(load_text(0x1f11), 0x18e, b, 0);
    draw_centred_text(load_text(0x1f14), 0x18e, b + 0x10, 0);
    text_colour = 0xb;
    for (; facility < 6; facility = facility + 1) {
        b = facility * 0x14 + 0x5c;
        draw_text(load_text(the_id++), 0x23, b, 0);
        draw_money("", facility_build_costs[facility], 0xf0, b, 0);
        draw_money("", facility_sale_values[facility], 0x136, b, 0);
        draw_money("", facility_running_costs[facility], 0x17c, b, 0);
        state_3 = (unsigned int)teams[player_team].facility_state[facility];
        if (state_3 == 1) {
            draw_picture(0, 0xd2, facility * 0x14 + 0x5c, 0x14, 0x14, graphics_buffer + 0xc60c);
        }
        if (teams[player_team].facility_state[facility] == 2) {
            state_3 = facility * 2 + 1;
        }
        else if (teams[player_team].facility_state[facility] == 1) {
            state_3 = facility * 2;
        }
        else {
            state_3 = -1;
        }
        if (state_3 >= 0) {
            draw_picture(state_3, the_ybase[facility], the_xbase[facility], 0x41, 0x41, graphics_buffer);
        }
    }
}
