/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00462e60.

extern char acquire_kind;
void show_acquire_part_panel();

void open_acquire_part_panel(char kind)
{
    acquire_kind = kind;
    show_acquire_part_panel();
}
