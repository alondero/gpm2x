/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f00f0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "supplier.h"
#include "control.h"
#include "team.h"

extern char currency_glyph;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern unsigned char * supplier_bars[];
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int draw_page_background(char background);
int draw_negotiation_strip(void);
int draw_contract_details(int supplier, unsigned int text, unsigned int races);
int sprintf();

void draw_tyre_contract_page(void)
{
    int other_team;
    int supplier;
    int i;
    int the_outer_loop;
    int g;
    char this_text[36];
    int final_y_7;
    int final_x_7;
    int this_count;

    supplier = 0;
    draw_page_background(0x1b);
    draw_negotiation_strip();
    g = draw_panel_text(load_text(0x3af6), 0x1e, 0x35, 4, 0xb) + 10;
    draw_panel_text(load_text(0x1a31), g, 0x35, 6, 0xb);
    i = 0x43;
    draw_panel_text(load_text(0x1a2d), 0xe4, i, 0, 0xdc);
    sprintf(this_text, load_text(0x1a2e), (unsigned int)(unsigned char)currency_glyph);
    draw_panel_text(this_text, 0x140, i, 0, 0xdc);
    draw_panel_text(load_text(0x22e5), 0x140, i + 0xc, 0, 0xdc);
    g = 0x18b;
    draw_panel_text(load_text(0x1a2f), g, i, 0, 0xdc);
    draw_panel_text(load_text(0x1a30), g, i + 0xc, 0, 0xdc);
    i = i + 0x18;
    for (the_outer_loop = 0; the_outer_loop < 5; the_outer_loop = the_outer_loop + 1) {
        supplier = page_controls[the_outer_loop + 2].value;
        if (teams[player_team].tyre_supplier == supplier) {
            text_colour = 100;
        }
        else {
            text_colour = 0xb;
        }
        draw_panel_text(supplier_bars[tyre_suppliers[supplier].quality], 0xe4, i, 0,
            (int)text_colour);
        if (teams[player_team].tyre_supplier == supplier) {
            sprintf(this_text, "%ld", teams[player_team].tyre_cost);
        }
        else {
            sprintf(this_text, "%ld", tyre_suppliers[supplier].price);
        }
        draw_panel_text(this_text, 0x14f, i, 0, (int)text_colour);
        this_count = 0;
        for (other_team = 0; other_team < 0xd; other_team = other_team + 1) {
            if ((teams[other_team].control != 2) &&
                (teams[other_team].tyre_supplier == supplier)) {
                this_count = this_count + 1;
            }
        }
        sprintf(this_text, "%d", this_count);
        draw_panel_text(this_text, 0x195, i, 0, (int)text_colour);
        i = i + 0x26;
    }
    final_y_7 = 0xcb;
    final_x_7 = 0x171;
    if (teams[player_team].tyre_supplier != 5) {
        draw_contract_details((unsigned int)teams[player_team].tyre_supplier,
            tyre_suppliers[(unsigned int)teams[player_team].tyre_supplier].name,
            (unsigned int)teams[player_team].tyre_races_left);
    }
    else {
        draw_contract_details(-1, 0, 0);
    }
}
