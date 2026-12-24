/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00477030.

#include "team.h"

extern unsigned int page_choice_1[];
extern unsigned char team_names;
extern short player_team;
extern unsigned char text_colour;
extern unsigned char * manager_names[];
int draw_text(unsigned char *text, int x, int y, int font);
unsigned int team_has_no_parts(unsigned int team);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);

void draw_technology_teams(void)
{
    int other_team;
    int i;
    int lines_drawn;

    for (other_team = 0, lines_drawn = 0; other_team < 0xd; other_team = other_team + 1) {
        if ((other_team != player_team) && (teams[other_team].control != 2)) {
            if (team_has_no_parts(other_team) == 0) {
                if (other_team == page_choice_1[0]) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
                i = lines_drawn * 0x10 + 0x6e;
                lines_drawn = lines_drawn + 1;
                draw_text(&team_names + (unsigned int)teams[other_team].name * 0x14, 0x32, i,
                    0);
                draw_text(manager_names[teams[other_team].manager], 0xa0,
                    i, 0);
                draw_money("", (6 - (unsigned int)teams[other_team].security_adviser) * 10000, 0x125,
                    i, 0);
            }
        }
    }
}
