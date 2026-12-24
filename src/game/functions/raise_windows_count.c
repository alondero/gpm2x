/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8c20.

extern int windows_shown_count;
extern char windows_are_shown;

void raise_windows_count()
{
    if (++windows_shown_count >= 0) {
        windows_are_shown = 1;
    } else {
        windows_are_shown = 0;
    }
}
