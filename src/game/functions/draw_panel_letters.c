/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00427c90.

int draw_letter(unsigned int letter, unsigned int x, unsigned int y, unsigned char font);
unsigned int panel_letter_width(unsigned char letter);

void draw_panel_letters(char *text, int x, int y)
{
    unsigned char letter;
    int the_x;

    the_x = x;
    while ((letter = *text++) != 0) {
        if (letter == 0x7e) {
            x = the_x;
            y = y + 0x10;
            continue;
        }
        draw_letter(letter - 0x20, x, y, 8);
        x = x + panel_letter_width(letter);
    }
}
