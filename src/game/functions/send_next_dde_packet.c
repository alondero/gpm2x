/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00534cb0.

extern int dde_queue_length[];
extern int dde_queue_place;
extern int dde_queue[];
extern int dde_queue_size[];
extern int dde_queue_data[];
extern int dde_queue_machine[];
extern unsigned char dde_is_ready;
extern int packet_topic;
extern int dde_topic;
extern int dde_instance;
void stop_dde_timer();
int notices_are_answered();
void free_dde_data();
void remove_repeated_dde_packets();
void post_dde_advise();

void send_next_dde_packet(int machine)
{
    int i;

    stop_dde_timer();
    if (notices_are_answered(machine) == 0) {
        return;
    }
    if (dde_queue_length[0] != 0) {
        free_dde_data(dde_queue[dde_queue_place]);
        dde_queue_length[0]--;
        for (i = 0; i < dde_queue_length[0]; i++) {
            dde_queue[i] = (dde_queue + 1)[i];
            dde_queue_size[i] = (dde_queue_size + 1)[i];
            dde_queue_data[i] = (dde_queue_data + 1)[i];
            dde_queue_machine[i] = (dde_queue_machine + 1)[i];
        }
        dde_queue[dde_queue_length[0]] = 0;
    }
    remove_repeated_dde_packets();
    if (dde_queue[dde_queue_place] != 0) {
        dde_is_ready = 1;
        post_dde_advise(dde_instance, dde_topic, packet_topic);
    } else {
        dde_is_ready = 1;
    }
}
