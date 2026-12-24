/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f430.

#include "text_field.h"
#include "control.h"

extern unsigned char panel_text;
extern unsigned int panel_control;
extern unsigned int last_text_field;
int open_panel_text_field(int control, unsigned int length, unsigned int text, unsigned int flags);

void edit_panel_text_field(int control)
{
    text_field.flags = 0;
    last_text_field = panel_control;
    open_panel_text_field(control, panel_controls[control].text_x,
        &panel_text + control * 0x32, text_field.flags | 2);
}
