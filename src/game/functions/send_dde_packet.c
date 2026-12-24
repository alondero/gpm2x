/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005354c0.

extern int dde_topic;
extern int packet_topic;
extern unsigned char dde_is_ready;
extern int dde_instance;
void post_dde_advise(int instance, int topic, int item);
void queue_dde_packet();

void send_dde_packet(int machine, int data, int size)
{
    queue_dde_packet(machine, data, size);
    if (dde_is_ready != 0) {
        post_dde_advise(dde_instance, dde_topic, packet_topic);
    }
}
