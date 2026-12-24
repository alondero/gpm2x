/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004742b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned int page_choice_1;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);

void draw_loan_amount_panel(void)
{
    int i;

    i = 0x14;
    if (page_choice_1 == 1) {
        draw_panel_text(load_text(0x2260), i, 0x1e, 0, 0xdc);
        draw_panel_text(load_text(0x2261), i, 0x2a, 0, 0xdc);
    }
    else {
        text_colour = 0xdc;
        draw_panel_text(load_text(0x2262), 0x14, 0x1e, 0, 0xdc);
    }
}
