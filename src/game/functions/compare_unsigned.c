/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00511610.

int compare_unsigned(unsigned int *first, unsigned int *second)
{
    unsigned int first_number;
    unsigned int second_number;

    first_number = *first;
    second_number = *second;
    if (first_number > second_number) {
        return 1;
    } else {
        if (first_number < second_number) {
            return -1;
        } else {
            return 0;
        }
    }
}
