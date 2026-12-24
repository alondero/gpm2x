/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004486c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern char team_names;
extern unsigned int panel_y;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int draw_panel_title(int as_heading);

void draw_team_to_play_panel(void)
{

    draw_panel_title(0);
    draw_aligned_text(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x140,
        panel_y + 0x23, 0xb, 0, 4);
    text_colour = 0xb;
    draw_centred_text(load_text(0x127e), 0x140, panel_y + 0x41, 0);
}
