/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538e60.

extern int direct_play_message;
int receive_direct_play(int, int, int, int, int);
void direct_play_system_message();
void receive_link_packet();

int poll_link_messages(void)
{
    int result_a;
    unsigned int packet_size;
    int sender;
    int this_receiver;

    packet_size = 0x61a8;
    do {
        sender = 0;
        this_receiver = 0;
        result_a = receive_direct_play((int)&sender, (int)&this_receiver, 1, (int)&direct_play_message, (int)&packet_size);
        if (result_a == 0x8877001e) {
            continue;
        }
        if (result_a == 0 && (packet_size >= 1 || packet_size >= 4)) {
            if (sender == 0) {
                direct_play_system_message((int)&direct_play_message, packet_size, sender, this_receiver);
            } else {
                receive_link_packet((int)&direct_play_message, packet_size, sender, this_receiver);
            }
        } else {
            goto loop_exit;
        }
    } while (1);
loop_exit:
    return result_a;
}
