/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050ab50.

extern int input_is_held;

int input_is_free()
{
    return input_is_held == 0 ? 1 : 0;
}
