/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043fad0.

#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned char panel_text;
extern unsigned int scratch_buffer;
extern unsigned int panel_control;
int show_customise_driver_panel(void);
int next_panel_text_field(int first, int last);
int atol();

void driver_salary_panel_action(void)
{
    int i;
    long entered;

    i = 0;
    if (panel_control == -1) {
        next_panel_text_field(2, 4);
    }
    else if (panel_control == 0) {
        for (; i < 3; i = i + 1) {
            entered = atol(&panel_text + (i + 2) * 50);
            switch (i) {
            case 0:
                drivers[page_choice_2].salary = entered;
                drivers[page_choice_2].asking_price =
                    drivers[page_choice_2].salary;
                *(unsigned int *)(scratch_buffer + 0x2c) = drivers[page_choice_2].asking_price;
                *(unsigned int *)(scratch_buffer + 4) = drivers[page_choice_2].salary;
                break;
            case 1:
                drivers[page_choice_2].race_bonus = entered;
                *(long *)(scratch_buffer + 0x18) = entered;
                break;
            case 2:
                drivers[page_choice_2].championship_bonus = entered;
                *(long *)(scratch_buffer + 0x1c) = entered;
                break;
            }
        }
    }
    if ((panel_control == 0) || (panel_control == 1)) {
        show_customise_driver_panel();
    }
}
