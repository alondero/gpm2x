/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004733b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_page_background(char background);
int draw_loan_details(void);

void draw_bank_loans_page(void)
{
    int x_2;

    draw_page_background(0x18);
    x_2 = draw_panel_text(load_text(0x3afe), 0x1e, 0x40, 4, 0xb) + 10;
    draw_panel_text(load_text(0x3aff), x_2, 0x40, 6, 0xb);
    draw_loan_details();
}
