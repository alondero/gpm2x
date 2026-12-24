/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00481710.

extern unsigned char pit_queue[];
extern unsigned char pit_queue_count;

void remove_from_pit_queue(unsigned int place)
{
    int i;
    int count;

    count = 0;
    if (pit_queue_count == 0) {
    }
    else {
        for (i = 0; i < (int)(unsigned int)pit_queue_count; i = i + 1) {
            if (i != place) {
                pit_queue[count] = pit_queue[i];
                count = count + 1;
            }
        }
        --pit_queue_count;
    }
}
