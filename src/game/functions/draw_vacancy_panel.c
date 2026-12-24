/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cfb80.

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

void draw_vacancy_panel(void)
{
    char this_text[200];
    int this_loop;
    int e;
    int f;

    e = 0x15e;
    f = 0x50;
    this_loop = 0;
    load_backdrop("td_pman2.pcx", 0x34);
    text_colour = 0xb;
    draw_text(manager_names[teams[player_team].manager], e,
        f, 0);
    f = f + 0x14;
    if (events[(unsigned int)event_index].kind == 17) {
        sprintf(this_text, load_text(0x1b6e), load_title(events[(unsigned int)event_index].values[1] + 0x131));
    }
    else {
        sprintf(this_text, load_text(0x1b6e), load_title(events[(unsigned int)event_index].kind + 0x11f));
    }
    draw_text(this_text, e, f, 0);
    if (events[(unsigned int)event_index].kind == 17) {
        for (; this_loop < 2; this_loop = this_loop + 1) {
            f = f + 0x10;
            draw_text((unsigned char *)load_text(this_loop + 0x8bb), e, f, 0);
        }
    }
    else {
        for (; this_loop < 5; this_loop = this_loop + 1) {
            f = f + 0x10;
            draw_text((unsigned char *)load_text(this_loop + 0x8b6), e, f, 0);
        }
    }
}
