/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00460e50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int frame_controls(int first, int last, unsigned int flags);

void draw_build_facility_panel(void)
{
    unsigned int the_colour;
    UINT this_string_id;
    int the_facility;
    int i;

    the_facility = 0;
    i = 0x32;
    this_string_id = 0x1cca;
    frame_controls(2, panel_control_count - 1, 1);
    draw_panel_text(load_text(0x1cd6), 0x14, 0x1e, 0, 0xdc);
    for (; the_facility < 6; the_facility = the_facility + 1) {
        if (teams[player_team].facility_state[the_facility] == 0) {
            if (the_facility == page_choice_1) {
                the_colour = 0xdc;
            }
            else {
                the_colour = 0xb;
            }
            draw_panel_text(load_text(this_string_id), 0x14, i, 0, the_colour);
            i = i + 0x12;
        }
        this_string_id = this_string_id + 1;
    }
    if (i == 0x32) {
        page_choice_2 = 1;
    }
}
