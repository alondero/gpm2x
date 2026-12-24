/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00494020.

extern unsigned short race_flags;
void set_grid_from_qualifying();
void show_page();

void leave_qualifying_panel()
{
    if (race_flags & 8) {
    } else {
        set_grid_from_qualifying();
        show_page(0);
    }
}
