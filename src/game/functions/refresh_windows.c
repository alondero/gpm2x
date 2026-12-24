/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a1850.

void refresh_helicopter_title();
void redraw_small_windows();
void restore_window();

void refresh_windows()
{
    int unread;

    unread = 0;
    refresh_helicopter_title();
    redraw_small_windows();
    restore_window(0);
    return;
}
