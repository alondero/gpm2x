/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f2290.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "supplier.h"
#include "control.h"
#include "team.h"

extern unsigned char currency_glyph;
extern unsigned int page_choice_1;
extern unsigned char text_buffer[];
extern short player_team;
extern signed char text_colour;
extern unsigned int app_instance;
extern unsigned char * supplier_bars[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int draw_page_background(char background);
int draw_negotiation_strip(void);
int draw_contract_details(int supplier, unsigned int text, unsigned int races);
int sprintf();

void draw_security_contract_page(void)
{
    int the_loop;
    unsigned int security_firm;
    int row_2;
    int next_x_2;
    char text_9[152];
    int this_count;
    int team;

    security_firm = 0;
    draw_page_background(0x1a);
    draw_negotiation_strip();
    next_x_2 = draw_panel_text(load_text(0x3af6), 0x1e, 0x35, 4, 0xb) + 10;
    draw_panel_text(load_text(0x223f), next_x_2, 0x35, 6, 0xb);
    row_2 = 0x43;
    draw_panel_text(load_text(0x891), 0xc6, row_2, 0, 0xdc);
    sprintf(text_9, load_text(0x892), (unsigned int)currency_glyph);
    draw_panel_text(text_9, 0x11e, row_2, 0, 0xdc);
    draw_panel_text(load_text(0x2240), 0x15f, row_2, 0, 0xdc);
    draw_panel_text(load_text(0x2241), 0x15f, row_2 + 0xc, 0, 0xdc);
    row_2 = row_2 + 0x18;
    for (the_loop = 0; the_loop < 5; the_loop = the_loop + 1) {
        security_firm = page_controls[the_loop + 2].value;
        if (teams[page_choice_1].security_adviser == security_firm) {
            text_colour = 'd';
        }
        else {
            text_colour = 11;
        }
        draw_panel_text(supplier_bars[security_firms[security_firm].quality], 0xc6, row_2, 0,
            text_colour);
        if (teams[player_team].security_adviser == security_firm) {
            sprintf(text_9, "%ld", teams[player_team].security_cost);
        }
        else {
            sprintf(text_9, "%d", security_firms[security_firm].price);
        }
        draw_panel_text(text_9, 0x11e, row_2, 0, (int)text_colour);
        this_count = 0;
        for (team = 0; team < 0xd; team = team + 1) {
            if ((teams[team].control != 2) &&
                (teams[team].security_adviser == security_firm)) {
                this_count = this_count + 1;
            }
        }
        sprintf(text_9, "%d", this_count);
        draw_panel_text(text_9, 0x16a, row_2, 0, (int)text_colour);
        row_2 = row_2 + 0x26;
    }
    if (teams[page_choice_1].security_adviser == 5) {
        text_colour = 'd';
    }
    else {
        text_colour = 11;
    }
    draw_panel_text(load_text(900), 0xc6, row_2, 0, (int)text_colour);
    draw_panel_text(load_text(900), 0x11e, row_2, 0, (int)text_colour);
    this_count = 0;
    for (team = 0; team < 0xd; team = team + 1) {
        if (teams[team].security_adviser == 5) {
            this_count = this_count + 1;
        }
    }
    draw_number(this_count, 0x16a, row_2, (int)text_colour);
    if (teams[player_team].security_adviser != 5) {
        draw_contract_details(teams[player_team].security_adviser,
            security_firms[(unsigned int)teams[player_team].security_adviser].name,
            teams[player_team].security_races_left);
    }
    else {
        draw_contract_details(0xffffffff, 0, 0);
    }
}
