/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00516bb0.

#include "car.h"

extern int pit_stop_choice;
extern int page_choice_3;
void draw_driver_comments();
void draw_tyre_sets();
void reset_tyre_pressure();

void pit_tyres_chosen(char command)
{
    if (command != -1) {
        cars[page_choice_3].tyres[pit_stop_choice].condition = 0x64;
        cars[page_choice_3].tyres[pit_stop_choice].laps = 0;
        cars[page_choice_3].tyres[pit_stop_choice].compound = command + 7;
        cars[page_choice_3].tyre_set = *(unsigned char *)&pit_stop_choice;
        reset_tyre_pressure(page_choice_3);
    }
    draw_tyre_sets(1);
    draw_driver_comments(1);
}
