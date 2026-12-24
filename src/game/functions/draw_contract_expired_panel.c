/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cf4c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "event.h"
#include "team.h"

extern unsigned char event_index;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern unsigned char title_buffer[];
extern unsigned int app_instance;
extern unsigned char * manager_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int load_backdrop(char *name, unsigned int flags);
int sprintf();

void draw_contract_expired_panel(void)
{
    int i;
    char the_text[272];
    int j;

    i = 0x140;
    j = 0x5f;
    load_backdrop("td_pman2.pcx", 0x34);
    text_colour = 0xb;
    draw_text(manager_names[teams[player_team].manager], i,
        j, 0);
    j = j + 0x14;
    if (events[(unsigned int)event_index].kind == 0x11) {
        sprintf(the_text, load_text(0x1b6d), load_title(events[(unsigned int)event_index].values[1] + 0x131));
    }
    else {
        sprintf(the_text, load_text(0x1b6d), load_title(events[(unsigned int)event_index].kind + 0x11f));
    }
    draw_text(the_text, i, j, 0);
    j = j + 0x10;
    draw_text(load_text(0x8ad), i, j, 0);
    j = j + 0x10;
    draw_text(load_text(0x8ae), i, j, 0);
    j = j + 0x10;
    draw_text(load_text(0x8af), i, j, 0);
}
