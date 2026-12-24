/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509780.

#define WIN32_LEAN_AND_MEAN
#define memmove memmove_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memmove
#undef sprintf
#include "network_state.h"

extern unsigned char stored_packets;
extern unsigned char outgoing_packet;
extern char has_baton;
extern int packet_count;
char send_serial_packet(char kind);
int write_link_packet(unsigned char kind, int size);
int log_network_text(LPARAM lparam);
int memmove();
int sprintf();

void send_stored_packets(void)
{
    char the_final_text[100];
    char done_text_3[100];
    char tag_kind;
    int the_copy_index;
    unsigned char *out_4;
    int packet_index_9;
    unsigned char *packet_2;

    if (packet_count < 1) {
        goto queue_done;
    }
    {
        log_network_text("Stored Packets Sent");
        packet_index_9 = 0;
        do {
            out_4 = &outgoing_packet;
            packet_2 = &stored_packets + packet_index_9 * 0x7f;
            network.packet_length = *packet_2;
            tag_kind = packet_2[4];
            for (the_copy_index = 0; the_copy_index < (int)(unsigned int)network.packet_length; the_copy_index = the_copy_index + 1) {
                *out_4 = *packet_2;
                packet_2 = packet_2 + 1;
                out_4 = out_4 + 1;
            }
            *out_4 = 0;
            if (send_serial_packet(tag_kind) == 0) {
                for (the_copy_index = 0; the_copy_index < packet_count - packet_index_9; the_copy_index = the_copy_index + 1) {
                    memmove(&stored_packets + the_copy_index * 0x7f, &stored_packets + (packet_index_9 + the_copy_index) * 0x7f, 0x7f);
                }
                if ((packet_count -= packet_index_9) < 0) {
                    packet_count = 0;
                }
                if (has_baton == 1) {
                    write_link_packet(1, 0);
                    log_network_text("BATON BACK - message sent for immediate return of baton");
                }
                sprintf(done_text_3, "packet bin = %d, done=%d", packet_count, packet_index_9);
                log_network_text(done_text_3);
                return;
            }
            packet_index_9 = packet_index_9 + 1;
        } while (packet_index_9 < packet_count);
        packet_count = 0;
        sprintf(the_final_text, "packet bin = %d", packet_count);
        log_network_text(the_final_text);
    }
queue_done:
    ;
}
