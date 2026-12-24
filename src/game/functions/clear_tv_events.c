/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00520e30.

extern int coverage_queue_length;

void clear_tv_events()
{
    coverage_queue_length = 0;
}
