/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004037b0.

extern int grouped_text;
int draw_text();
int _itoa();

int draw_number(int number, int x, int y, int font)
{
    _itoa(number, &grouped_text, 0xa);
    return draw_text(&grouped_text, x, y, font);
}
