/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004faff0.

#include "track.h"
#include "team.h"

extern char page_text;
extern short player_team;
int draw_control(int control, unsigned int flags);
int draw_training_area(int redraw);
int sprintf();

void training_area_chosen(char training_area)
{
    if (training_area != -1) {
        teams[player_team].training_area = training_area;
        draw_training_area(1);
        if (training_area == 4) {
            sprintf((char *)&page_text + 0x1c2, "%d", (unsigned int)session_track.laps);
            draw_control(9, 0);
        }
    }
}
