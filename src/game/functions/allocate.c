/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00534c60.

extern int allocation_count;
int malloc();

int allocate(int *pointer, int size)
{
    int buffer;

    buffer = malloc(size);
    if (buffer == 0) {
        return 8;
    }
    *pointer = buffer;
    allocation_count++;
    return 0;
}
