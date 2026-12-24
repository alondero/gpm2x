/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00516ab0.

#include "car.h"

extern int panel_control;
extern int pit_stop_choice;
extern int page_choice_3;
void close_panel();
void draw_tyre_sets();

void pit_job_menu_panel_action(void)
{
    int mode;

    mode = panel_control;
    goto condition;
body:
    cars[page_choice_3].tyres[pit_stop_choice].condition = 100;
    cars[page_choice_3].tyres[pit_stop_choice].laps = 0;
    cars[page_choice_3].tyres[pit_stop_choice].compound = panel_control + 6;
    cars[page_choice_3].tyre_set = pit_stop_choice;
tail:
    do {
        close_panel(0);
        if (panel_control != 0) {
            draw_tyre_sets(1);
        }
        goto end;
    dead_end_jump: goto end;
    condition: ;
    } while (mode == 0);
    goto body;
end:
    ;
}
