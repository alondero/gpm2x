/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004030f0.

extern int grouped_text;
int _itoa();

void number_to_text(int number)
{
    _itoa(number, &grouped_text, 0xa);
}
