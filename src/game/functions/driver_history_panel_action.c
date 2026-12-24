/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043f590.

#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned char panel_text;
extern unsigned int scratch_buffer;
extern unsigned int panel_control;
int show_customise_driver_panel(void);
int next_panel_text_field(int first, int last);
int atoi();

void driver_history_panel_action(void)
{
    int value_2;
    int this_loop;

    this_loop = 0;
    if (panel_control == -1) {
        next_panel_text_field(2, 8);
    }
    else if (panel_control == 0) {
        for (; this_loop < 7; this_loop = this_loop + 1) {
            value_2 = atoi(&panel_text + (this_loop + 2) * 5 * 10);
            switch(this_loop) {
            case 0:
                drivers[page_choice_2].races = (unsigned short)value_2;
                *(unsigned short *)(scratch_buffer + 0x20) = (unsigned short)value_2;
                break;
            case 1:
                drivers[page_choice_2].wins = (unsigned short)value_2;
                *(unsigned short *)(scratch_buffer + 0x22) = (unsigned short)value_2;
                break;
            case 2:
                drivers[page_choice_2].points = (unsigned short)value_2;
                *(unsigned short *)(scratch_buffer + 0x24) = (unsigned short)value_2;
                break;
            case 3:
                drivers[page_choice_2].poles = (unsigned short)value_2;
                *(unsigned short *)(scratch_buffer + 0x26) = (unsigned short)value_2;
                break;
            case 4:
                drivers[page_choice_2].fastest_laps = (unsigned short)value_2;
                *(unsigned short *)(scratch_buffer + 0x28) = (unsigned short)value_2;
                break;
            case 5:
                drivers[page_choice_2].points_finishes = (unsigned short)value_2;
                *(unsigned short *)(scratch_buffer + 0x2a) = (unsigned short)value_2;
                break;
            case 6:
                drivers[page_choice_2].championships = (unsigned char)value_2;
                *(unsigned char *)(scratch_buffer + 100) = (unsigned char)value_2;
                break;
            }
        }
        if (((int)(unsigned int)drivers[page_choice_2].races) <
            (int)(unsigned int)drivers[page_choice_2].wins) {
            drivers[page_choice_2].wins =
                drivers[page_choice_2].races;
        }
    }
    if ((panel_control == 0) || (panel_control == 1)) {
        show_customise_driver_panel();
    }
}
