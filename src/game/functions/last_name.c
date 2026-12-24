/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00520450.

int strrchr();

int last_name(int name)
{
    int result;

    result = strrchr(name, 0x20) + 1;
    if (result == 1) {
        result = name;
    }
    return result;
}
