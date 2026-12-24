/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cb710.

extern int ended_contracts;
int memcpy();

void keep_ended_contracts(int buffer, int size)
{
    memcpy(&ended_contracts, buffer, size);
}
