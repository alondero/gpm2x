/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f4b10.

int close_window();

void pass_on_close_window(int window)
{
    close_window(window);
}
