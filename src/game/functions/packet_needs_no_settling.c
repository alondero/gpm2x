/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507600.

int packet_needs_no_settling(int type)
{
    switch (type) {
    case 8:
    case 9:
    case 10:
        return 0;
    default:
        return 1;
    }
}
