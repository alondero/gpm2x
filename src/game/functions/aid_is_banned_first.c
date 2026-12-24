/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c3a00.

unsigned int aid_is_banned_first(int line)
{
    if ((((line == 2) || (line == 0)) || (line == 1)) ||
        (((line == 5 || (line == 6)) || (line == 8)))) {
        return 1;
    }
    else {
        return 0;
    }
}
