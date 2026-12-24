/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040faa0.

int recolour_screen();

void change_colours_for_report(int redraw)
{
    recolour_screen("remapcol.dat", redraw);
}
