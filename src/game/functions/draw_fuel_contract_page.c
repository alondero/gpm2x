/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f1110.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "supplier.h"
#include "engine.h"
#include "team.h"

extern unsigned char currency_glyph;
extern char engine_names;
extern unsigned char text_buffer[];
extern short player_team;
extern signed char text_colour;
extern int app_instance;
extern unsigned char * supplier_bars[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int draw_page_background(char background);
int draw_negotiation_strip(void);
int draw_contract_details(int supplier, unsigned int text, unsigned int races);
int engine_for_page(int team);
int sprintf();

void draw_fuel_contract_page(void)
{
    int the_scan;
    int the_team;
    int the_outer;
    int e;
    int d;
    int this_helper;
    char text_9[68];
    int this_count;

    the_outer = 0;
    e = 0x43;
    draw_page_background(0x26);
    draw_negotiation_strip();
    d = draw_panel_text(load_text(0x3af6), 0x1e, 0x35, 4, 0xb) + 10;
    draw_panel_text(load_text(0x1a32), d, 0x35, 6, 0xb);
    draw_panel_text(load_text(0x1a2d), 0xe4, e, 0, 0xdc);
    sprintf(text_9, load_text(0x1a2e), (unsigned int)currency_glyph);
    draw_panel_text(text_9, 0x140, e, 0, 0xdc);
    d = 0x18b;
    draw_panel_text(load_text(0x1a2f), d, e, 0, 0xdc);
    draw_panel_text(load_text(0x1a30), d, e + 0xc, 0, 0xdc);
    draw_panel_text(load_text(0x22f3), 0x1d2, e, 0, 0xdc);
    draw_panel_text(load_text(0x22f4), 0x1d2, e + 0xc, 0, 0xdc);
    e = e + 0x19;
    for (; the_outer < 5; the_outer = the_outer + 1) {
        if (teams[player_team].fuel_supplier == the_outer) {
            text_colour = 'd';
        }
        else {
            text_colour = 11;
        }
        draw_panel_text(supplier_bars[fuel_suppliers[the_outer].quality], 0xe4, e, 0,
            (int)(signed char)text_colour);
        if (teams[player_team].fuel_supplier == the_outer) {
            sprintf(text_9, "%ld", teams[player_team].fuel_cost);
        }
        else {
            sprintf(text_9, "%ld", fuel_suppliers[the_outer].price);
        }
        draw_text(text_9, 0x14f, e, (int)(signed char)text_colour);
        this_count = 0;
        for (the_team = 0; the_team < 0xd; the_team = the_team + 1) {
            if ((teams[the_team].control != 2) &&
                (teams[the_team].fuel_supplier == the_outer)) {
                this_count = this_count + 1;
            }
        }
        this_helper = engine_for_page((int)player_team);
        sprintf(text_9, "%d", this_count);
        draw_panel_text(text_9, 0x195, e, 0, (int)(signed char)text_colour);
        if ((this_helper < 0x10) && ((int)engines[this_helper].fuel_supplier == the_outer)) {
            draw_text(&engine_names + engines[this_helper].name * 0x14, 0x1d2, e, 0);
        }
        else {
            the_scan = 0;
            while (((int)engines[the_scan].fuel_supplier != the_outer) && (the_scan < 0x10)) {
                the_scan = the_scan + 1;
            }
            if (the_scan >= 0x10) {
                draw_text(load_text(0x22f5), 0x1d2, e, 0);
            }
            else {
                draw_text(&engine_names + engines[the_scan].name * 0x14, 0x1d2, e, 0);
            }
        }
        e = e + 0x26;
    }
    if (teams[player_team].fuel_supplier != 5) {
        draw_contract_details(teams[player_team].fuel_supplier,
            fuel_suppliers[(unsigned int)teams[player_team].fuel_supplier].name,
            teams[player_team].fuel_races_left);
    }
    else {
        draw_contract_details(0xffffffff, 0, 0);
    }
}
