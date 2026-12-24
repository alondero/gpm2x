/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004654a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "track.h"

extern short page_context;
extern char text_buffer[];
extern short player_team;
extern int app_instance;
int draw_cash(int team);
int draw_title_text(unsigned int text);
int sprintf();

void draw_page_title(void)
{
    char this_text[200];

    if (page_context == 5) {
        draw_title_text(load_text(0x2406));
    }
    else if (page_context == 7) {
        sprintf(this_text, load_text(0x2700), session_track.name);
        draw_title_text(this_text);
        draw_cash((int)player_team);
    }
}
