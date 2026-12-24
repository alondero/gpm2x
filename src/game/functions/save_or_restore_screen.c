/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408280.

int save_or_restore_area();

void save_or_restore_screen(int flags)
{
    save_or_restore_area(0, 0, 0x280, 0x1cc, flags);
}
