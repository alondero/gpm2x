/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403d00.

int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);

void draw_centred_text(unsigned int text_2, int x, unsigned int y, unsigned int font)
{
    int the_width;
    unsigned int the_text;

    the_text = text_2;
    the_width = 0;
    the_width = text_width(text_2, font);
    x = x - (the_width >> 1);
    draw_text(text_2, x, y, font);
    return;
}
