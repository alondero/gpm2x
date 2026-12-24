/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004816f0.

extern unsigned char pit_queue_count;

int pit_queue_length()
{
    return pit_queue_count;
}
