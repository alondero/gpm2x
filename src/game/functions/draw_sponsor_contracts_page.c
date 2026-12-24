/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047f9b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "window.h"
#include "text.h"
#include "team.h"

extern char text_buffer[];
extern int app_instance;
extern short player_team;
extern int page_choice_2;
extern char title_buffer[];
extern unsigned char *sponsor_names;
extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);
int sprintf();

void draw_sponsor_contracts_page(void)
{
    unsigned int j;
    int i;
    char the_text[232];
    unsigned int this_amount;
    int line;

    line = 0;
    j = page_choice_2;
    this_amount = 0;
    draw_page_background(0x46);
    text_colour = 0xb;
    draw_text_pair(load_text(0x3b3c), load_title(0x25e5), 0x5f, 100);
    text_colour = 0xdc;
    draw_text(load_text(0x1fab), 100, 0x86, 0);
    draw_text(load_text(0x1fac), 200, 0x86, 0);
    draw_text(load_text(0x1fad), 0x129, 0x86, 0);
    draw_text(load_text(0x1fae), 0x18d, 0x86, 0);
    for (; (line < 10 && (j < 0x16)); line = line + 1, j = j + 1) {
        i = line * 0x14 + 0x9b;
        if (teams[player_team].sponsor[j] == 0xff) {
            text_colour = 0xb;
            draw_text(load_text(8000), 100, i, 0);
            draw_text("----", 0x129, i, 0);
            draw_text("----", 0x18d, i, 0);
        }
        else {
            text_colour = 0xdc;
            draw_text((&sponsor_names)
                [teams[player_team].sponsor[j]], 100, i, 0);
            draw_money("",
                teams[player_team].sponsor_value[j] /
                (unsigned int)teams[player_team].sponsor_races[j], 0x129, i, 0);
            sprintf(the_text, "%d", (unsigned int)teams[player_team].sponsor_races_left[j]);
            draw_text(the_text, 0x18d, i, 0);
        }
        sprintf(the_text, "%c", (char)j + 0x41);
        draw_text(the_text, 200, i, 0);
    }
    text_colour = 0xb;
    for (j = 0; j < 0x16; j = j + 1) {
        if (teams[player_team].sponsor[j] != 0xff) {
            this_amount = this_amount + (((int *)(teams[player_team].sponsor_value))[j] *
                (unsigned int)teams[player_team].sponsor_races_left[j]) /
                (unsigned int)teams[player_team].sponsor_races[j];
        }
    }
    sprintf(the_text, load_text(0x1f4a), prefixed_money_text("", this_amount));
    draw_text(the_text, 100, 0x176, 0);
}
