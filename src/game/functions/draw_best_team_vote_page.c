/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00410640.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern int app_instance;
extern short current_year;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_page_background(char background);
char * ordinal_text();
int achievement_level();
int sprintf();

void draw_best_team_vote_page(void)
{
    unsigned int unread_8;
    char text_9[280];
    unsigned char this_text[12];

    unread_8 = 0;
    draw_page_background(0x5a);
    text_colour = 10;
    sprintf(text_9, load_text(0x241b),
        &team_names + (unsigned int)teams[player_team].name * 0x14, (int)current_year
        );
    draw_centred_text(text_9, 0x140, 0x191, 8);
    if (achievement_level((int)player_team) >= 9) {
        sprintf(text_9, load_text(0x241d),
            &team_names + (unsigned int)teams[player_team].name * 0x14);
    }
    else {
        sprintf(text_9, load_text(0x241c),
            &team_names + (unsigned int)teams[player_team].name * 0x14,
            ordinal_text(10 - achievement_level((int)player_team), this_text));
    }
    draw_centred_text(text_9, 0x140, 0x1b2, 8);
}
