/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ef570.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "supplier.h"
#include "team.h"

extern unsigned char currency_glyph;
extern unsigned int page_choice_1;
extern unsigned char text_buffer[];
extern unsigned short player_team;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned char * supplier_bars[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int draw_page_background(char background);
int draw_negotiation_strip(void);
int draw_contract_details(int supplier, unsigned int text, unsigned int races);
int sprintf();

void draw_spares_contract_page(void)
{
    int the_team;
    int this_temp;
    int this_count;
    char this_text[200];
    int the_outer;
    int e;

    the_outer = 0;
    draw_page_background(0x1c);
    draw_negotiation_strip();
    this_temp = draw_panel_text(load_text(0x3af6), 0x1e, 0x35, 4, 0xb) + 10;
    draw_panel_text(load_text(0x1a2c), this_temp, 0x35, 6, 0xb);
    e = 0x43;
    draw_panel_text(load_text(0x1a2d), 199, e, 0, 0xdc);
    sprintf(this_text, load_text(0x1a2e), (unsigned int)currency_glyph);
    draw_panel_text(this_text, 0x122, e, 0, 0xdc);
    this_temp = 0x15e;
    draw_panel_text(load_text(0x1a2f), this_temp, e, 0, 0xdc);
    draw_panel_text(load_text(0x1a30), this_temp, e + 0xc, 0, 0xdc);
    e = e + 0x19;
    for (; the_outer < 5; the_outer = the_outer + 1) {
        if (teams[page_choice_1].parts_supplier == the_outer) {
            text_colour = 100;
        }
        else {
            text_colour = 0xb;
        }
        draw_panel_text(supplier_bars[parts_suppliers[the_outer].quality], 199,
            the_outer * 0x26 + e, 0, text_colour);
        if (teams[(int)(short)player_team].parts_supplier == the_outer) {
            sprintf(this_text, "%ld", teams[(int)(short)player_team].parts_cost);
        }
        else {
            sprintf(this_text, "%ld", parts_suppliers[the_outer].price);
        }
        draw_panel_text(this_text, 0x130, the_outer * 0x26 + e, 0, (int)text_colour);
        this_count = 0;
        for (the_team = 0; the_team < 0xd; the_team = the_team + 1) {
            if ((teams[the_team].control != 2) &&
                (teams[the_team].parts_supplier == the_outer)) {
                this_count = this_count + 1;
            }
        }
        draw_number(this_count, 0x177, the_outer * 0x26 + e, 0);
    }
    if (teams[(int)(short)player_team].parts_supplier != 5) {
        draw_contract_details(teams[(int)(short)player_team].parts_supplier,
            parts_suppliers[(unsigned int)teams[(int)(short)player_team].parts_supplier].name,
            teams[(int)(short)player_team].parts_races_left);
    }
    else {
        draw_contract_details(0xffffffff, 0, 0);
    }
}
