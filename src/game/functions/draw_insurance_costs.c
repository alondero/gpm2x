/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00472930.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);

void draw_insurance_costs(void)
{

    unsigned int x_2;

    x_2 = draw_panel_text(load_text(0x223b), 0x22, 0x100, 0, 0xdc);
    text_colour = 0xb;
    draw_money("", 0x3d09, x_2, 0x100, 0);
    x_2 = draw_panel_text(load_text(0x223c), 0x22, 0x112, 0, 0xdc);
    text_colour = 0xb;
    draw_money("", teams[player_team].insurance_cost, x_2, 0x112, 0);
}
