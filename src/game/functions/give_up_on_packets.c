/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005088d0.

extern unsigned char outgoing_packet_kind;
extern int packet_count;
extern unsigned char unanswered_packets;
extern int serial_transfer_wanted;
void wait_for_network();
int send_file_over_serial();

int give_up_on_packets()
{
    if (outgoing_packet_kind == 4 || unanswered_packets != 0) {
        unanswered_packets++;
        if (unanswered_packets >= 0xa) {
            wait_for_network(0x7d0);
            serial_transfer_wanted = 1;
            unanswered_packets = 0;
            packet_count = 0;
            send_file_over_serial();
            return 1;
        }
    }
    return 0;
}
