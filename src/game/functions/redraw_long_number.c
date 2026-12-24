/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004432f0.

int sprintf();
void redraw_text();

void redraw_long_number(int number, int x, int y, int width, int font)
{
    char text[20];

    sprintf(text, "%ld", number);
    redraw_text(text, x, y, width, font);
    return;
}
