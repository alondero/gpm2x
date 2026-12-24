/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f8c50.

extern char windows_are_shown;
extern int windows_shown_count;

void forbid_windows()
{
    windows_are_shown = 0;
    windows_shown_count = 4294967286;
}
