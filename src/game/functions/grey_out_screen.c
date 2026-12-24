/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040fac0.

int recolour_screen();

void grey_out_screen(int redraw)
{
    recolour_screen("mapgf.dat", redraw);
}
