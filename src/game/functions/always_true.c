/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004015f0.

extern int activate_flag;

int always_true()
{
    if (activate_flag > 0) {
        return 1;
    } else {
        return 1;
    }
}
