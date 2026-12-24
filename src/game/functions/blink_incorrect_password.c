/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d3950.

extern unsigned int page_choice_2;
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);

void blink_incorrect_password(void)
{
    unsigned int colour;

    if (page_choice_2 != 0) {
        colour = 10;
        page_choice_2 = 0;
    }
    else {
        colour = 0xe0;
        page_choice_2 = 1;
    }
    draw_aligned_text("INCORRECT PASSWORD", 0x140, 0x104, colour, 0, 0xc);
}
