/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045f640.

#include "chassis.h"

extern int page_choice_1;
extern int page_choice_2;
void draw_panel_text();

void draw_copy_plans_panel()
{
    draw_panel_text(chassis[page_choice_1][page_choice_2].name, 0x21, 0xd7, 0, 0xb);
}
