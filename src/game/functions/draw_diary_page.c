/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004deaa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "rules.h"
#include "track.h"

extern short race_index;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned char title_buffer[];
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);

void draw_diary_page(void)
{
    int e;

    e = -1;
    if (rules.races_in_season == 0x10) {
        draw_page_background(0x2a);
    }
    else {
        draw_page_background(0x52);
    }
    text_colour = 0xb;
    draw_text_pair(load_text(0x3b3a), load_title(0x102c), 0x2d, 0x38);
    text_colour = 0xdc;
    draw_text(load_text(0x102d), 0x46, e * 0x14 + 0x6e, 0);
    draw_text(load_text(0x102e), 0xd7, e * 0x14 + 0x6e, 0);
    draw_text(load_text(0x102f), 0x15e, e * 0x14 + 0x6e, 0);
    text_colour = 0xb;
    for (e = 0; e < (int)(unsigned int)rules.races_in_season; e = e + 1) {
        draw_text(tracks[rules.season_tracks[e]].name, 0x46, e * 0x14 + 0x6e, 0
            );
        if (race_index > e) {
            draw_text(tracks[rules.season_tracks[e]].last_winner, 0xd7, e * 0x14 + 0x6e, 0);
            draw_text(tracks[rules.season_tracks[e]].last_winning_team, 0x15e, e * 0x14 + 0x6e, 0);
        }
        else {
            draw_text(load_text(0x1030), 0xd7, e * 0x14 + 0x6e, 0);
        }
    }
}
