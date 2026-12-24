/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f490.

#include "text_field.h"
#include "control.h"

extern unsigned char page_text;
extern unsigned int active_control;
extern unsigned int last_text_field;
int open_page_text_field(int control, unsigned int length, unsigned int text, unsigned int flags);

void edit_page_text_field(int control)
{
    text_field.flags = 0;
    last_text_field = active_control;
    open_page_text_field(control, page_controls[control].text_x,
        &page_text + control * 0x32, text_field.flags | 2);
}
