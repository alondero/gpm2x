/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004816a0.

extern char pit_queue_count;

void clear_pit_queue()
{
    pit_queue_count = 0;
}
