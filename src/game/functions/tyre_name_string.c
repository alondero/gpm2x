/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00514f50.

int tyre_name_string(int compound)
{
    int names[12] = {5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4};

    return names[compound] + 0x1dc4;
}
