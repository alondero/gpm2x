/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004076c0.

int call_after_in_slot();

void call_after_in_second_slot(int callback, int milliseconds)
{
    call_after_in_slot(callback, milliseconds, 1);
}
