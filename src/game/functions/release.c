/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00534e40.

extern int allocation_count;
int free();

void release(int *pointer)
{
    free(*pointer);
    *pointer = 0;
    allocation_count--;
}
