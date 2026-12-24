/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535b30.

extern int dde_queue_data[];
extern int packet_topic;
extern int dde_queue_size[];
extern int dde_instance;
int allocate();
int release();
int __stdcall DdeCreateDataHandle();

int make_dde_data(int machine)
{
    int result[2];

    result[0] = 0;
    if (allocate(&result[1], dde_queue_size[machine]) == 0) {
        result[0] = DdeCreateDataHandle(dde_instance, dde_queue_data[machine], dde_queue_size[machine], 0, packet_topic, 1, 0);
        release(&result[1]);
    }
    return result[0];
}
