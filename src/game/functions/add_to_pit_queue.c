/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004816c0.

extern char pit_queue[];
extern unsigned char pit_queue_count;

void add_to_pit_queue(char car)
{
    pit_queue[pit_queue_count] = car;
    pit_queue_count++;
}
