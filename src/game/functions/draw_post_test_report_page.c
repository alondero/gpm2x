/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051fe30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include "text.h"
#include "testing.h"
#include "team.h"

#pragma intrinsic(memset)
#undef sprintf
#undef strcpy

extern unsigned char team_names;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern unsigned char title_buffer[];
extern unsigned int app_instance;
int draw_text();
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int sprintf();
int strcpy();

void draw_post_test_report_page(void)
{
    int row_l;
    char place_text[135];
    int x;
    int g;
    int this_count;
    char text_9[320];

    x = 0x20;
    this_count = 0;
    place_text[0] = 0;
    memset(place_text + 1, 0, 0x86);
    g = 0x5a;
    draw_page_background(0x54);
    text_colour = 0xb;
    draw_text(load_text(0x2348), 0x20, 0x41, 0);
    text_colour = 0xdc;
    x = draw_text(load_text(0x2349), 0x20, g, 0);
    if (teams[player_team].test_went_wrong != 0) {
        strcpy(place_text, load_text(0x234a));
    }
    for (row_l = 0; row_l < 6; row_l = row_l + 1) {
        if (((1 << (unsigned char)row_l) & (unsigned int)test_results[player_team].programme) != 0) {
            sprintf(text_9, load_text(row_l + 0x234b), place_text);
            teams[player_team].test_benefits =
                teams[player_team].test_benefits | (unsigned char)(1 << (unsigned char)row_l);
            if (this_count == 1) {
                g = g + 0x10;
                x = draw_text(load_title(0x2352), 0x20, g, 0);
            }
            x = draw_text(text_9, x, g, 0);
            this_count = this_count + 1;
        }
    }
    if (test_results[player_team].programme == 0) {
        x = draw_text(load_text(0x2353), x, g, 0);
    }
    x = draw_text(".", x, g, 0);
    g = g + 0x20;
    for (row_l = 0; row_l < 4; row_l = row_l + 1) {
        text_colour = 0xdc;
        x = draw_text(load_text(0x2354), 0x20, g, 0);
        text_colour = 0xb;
        x = draw_text(driver_name(test_results[row_l].driver), x, g, 0);
        x = draw_text(", ", x, g, 0);
        text_colour = 0xdc;
        x = draw_text(&team_names +
            (unsigned int)teams[(unsigned int)test_results[row_l].team].name * 0x14,
            x, g, 0);
        g = g + 0x10;
        x = draw_text(load_text(0x2355), 0x20, g, 0);
        text_colour = 0xb;
        if (test_results[row_l].minutes == 9999) {
            sprintf(text_9, "-----");
        }
        else {
            sprintf(text_9, "%.2d:%.2d:%.3d", (unsigned int)test_results[row_l].minutes,
                (unsigned int)test_results[row_l].seconds,
                (unsigned int)test_results[row_l].fraction);
        }
        draw_text(text_9, x, g, 0);
        g = g + 0x10;
        if (row_l == 0) {
            text_colour = 100;
            g = g + 0x10;
            draw_text(load_text(0x2356), 0x20, g, 0);
            g = g + 0x10;
        }
    }
}
