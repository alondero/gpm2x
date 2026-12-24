/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f54e0.

int redraw_window();

void pass_on_redraw_window(int window)
{
    redraw_window(window);
}
