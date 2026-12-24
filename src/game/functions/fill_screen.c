/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004057e0.

extern char *framebuffer;

void fill_screen(char value)
{
    char *cursor;
    int index;

    cursor = framebuffer;
    for (index = 0; index < 0x47b80; index++) {
        *cursor = value;
        cursor++;
    }
}
