/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044c430.

#include "team.h"

extern unsigned char chosen_link_team;
extern unsigned char team_names;
extern unsigned int page_choice_1;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int as_heading);
int frame_controls(int first, int last, unsigned int flags);

void draw_link_team_selection_panel(void)
{
    unsigned int team;
    unsigned int colour;

    team = 0;
    draw_panel_title(0);
    frame_controls(3, 0xf, 1);
    for (; (int)team < 0xd; team = team + 1) {
        colour = 0xb;
        if (page_choice_1 == team) {
            colour = 0xdc;
        }
        if (chosen_link_team == team) {
            colour = 0xe0;
        }
        draw_panel_text(&team_names + (unsigned int)teams[team].name * 0x14, 0x16,
            team * 0x11 + 0x1e, 0, colour);
    }
}
