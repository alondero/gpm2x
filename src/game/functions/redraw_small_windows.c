/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5500.

int redraw_window(int window);

void redraw_small_windows(void)
{
    int window;

    for (window = 1; window < 7; window = window + 1) {
        redraw_window(window);
    }
}
