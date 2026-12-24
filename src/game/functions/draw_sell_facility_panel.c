/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00461470.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned int page_choice_1[];
extern unsigned int page_choice_2;
extern unsigned char text_buffer[];
extern unsigned short player_team;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int frame_controls(int first, int last, unsigned int flags);

void draw_sell_facility_panel(void)
{
    int the_colour;
    int this_string_id;
    int this_index;
    int i;

    this_index = 0;
    i = 0x32;
    this_string_id = 0x1cca;
    frame_controls(2, panel_control_count - 1, 1);
    draw_panel_text(load_text(0x1cdc), 0x14, 0x1e, 0, 0xdc);
    for (; this_index < 6; this_index = this_index + 1) {
        if (teams[(int)(short)player_team].facility_state[this_index] == 2) {
            if (this_index == (int)page_choice_1[0]) {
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
