/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403950.

int draw_text();

void draw_vertical_text(char *text, int x, int y, int font)
{
    char buf[2] = {0, 0};

    while (buf[0] = *text++) {
        draw_text(buf, x, y, font);
        y += 0xa;
    }
}
