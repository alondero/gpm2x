/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004075d0.

extern short invented_name_number;

int next_invented_name()
{
    invented_name_number++;
    if (invented_name_number == 0x32) {
        invented_name_number = 0;
    }
    return invented_name_number;
}
