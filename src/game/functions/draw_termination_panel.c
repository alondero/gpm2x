/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00418f70.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern unsigned int contract_person_name;
extern unsigned int asking_price;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void draw_termination_panel(void)
{
    char this_text [200];

    text_colour = 0xb;
    sprintf(this_text, load_text(0x1feb), prefixed_money_text("", asking_price), contract_person_name);
    draw_text(this_text, panel_x + 0x19, 100, 0);
}
