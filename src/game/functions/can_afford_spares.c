/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004efe60.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "supplier.h"
#include "team.h"

extern unsigned char text_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
unsigned char * money_text(unsigned int amount);
int sprintf();

int can_afford_spares(int team, int supplier)
{
    char this_text[200];
    unsigned int the_cost;

    the_cost = parts_suppliers[supplier].quality;
    the_cost = the_cost * 1000000;
    if (teams[team].cash >= the_cost) {
        return 1;
    }
    sprintf(this_text, load_text(0x2708), money_text(the_cost));
    show_message(main_window, this_text, load_text(0x2221), 0);
    return 0;
}
