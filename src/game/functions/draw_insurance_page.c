/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004725b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"
#include "window.h"

extern char currency_glyph;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_panel_text();
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int draw_insurance_costs(void);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_insurance_page(void)
{
    int loop;
    int this_position;
    int x;
    char text_9[92];

    this_position = 0x172;
    draw_page_background(0x19);
    x = draw_panel_text(load_text(0x3afe), 0x1e, 0x40, 4, 0xb) + 10;
    draw_panel_text(load_text(0x17c0), x, 0x40, 6, 0xb);
    draw_panel_text(load_text(0x2234), 0x22, 0x68, 0, 100);
    draw_panel_text(load_text(0x2235), 0x22, 0x9a, 0, 100);
    draw_panel_text(load_text(0x2236), 0x22, 0xcc, 0, 100);
    draw_panel_text(driver_name(page_choice_1), 0x22, 0x7c, 0, 100);
    draw_panel_text(driver_name(page_choice_2), 0x22, 0xae, 0, 100);
    if (0 <= page_choice_3) {
        draw_panel_text(driver_name(page_choice_3), 0x22, 0xe0, 0, 100);
    }
    else {
        draw_panel_text(load_text(0x85c), 0x22, 0xe0, 0, 100);
    }
    draw_panel_text(load_text(0x2237), 0x56, 0x54, 0, 0xdc);
    draw_panel_text(load_text(0x2238), 0xb5, 0x54, 0, 0xdc);
    draw_panel_text(load_text(0x2239), 0x10b, 0x54, 0, 0xdc);
    sprintf(text_9, load_text(0x223a), (unsigned int)(unsigned char)currency_glyph);
    draw_panel_text(text_9, 0x161, 0x54, 0, 0xdc);
    this_position = 0x36;
    text_colour = 0xb;
    for (loop = 0; loop < 3; loop = loop + 1) {
        this_position = this_position + 0x32;
        draw_money("", teams[player_team].insurance_premium[loop],
            0x16a, this_position, 0);
    }
    draw_insurance_costs();
}
