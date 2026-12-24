/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005094f0.

#define WIN32_LEAN_AND_MEAN
#define memcmp memcmp_hidden
#define memmove memmove_hidden
#include <windows.h>
#undef memcmp
#undef memmove
#include "network_state.h"

extern int packet_count;
extern unsigned char session_type;
extern unsigned char outgoing_packet;
extern unsigned char race_speed;
extern unsigned char stored_packets[];
extern unsigned char outgoing_packet_kind[];
int update_race_panel(unsigned int mask, unsigned int now);
int log_network_text(LPARAM lparam);
int cull_packets(void);
int memcmp();
int memmove();

void store_packet(void)
{
    unsigned char *packet_2;
    unsigned char *this_source;
    int the_counter;

    if ((outgoing_packet_kind[0] == 1) || (outgoing_packet_kind[0] == 7)) {
    }
    else {
        if (0 < packet_count) {
            this_source = &outgoing_packet;
            for (the_counter = 0; the_counter < packet_count; the_counter = the_counter + 1) {
                packet_2 = stored_packets + the_counter * 0x7f;
                if (outgoing_packet_kind[0] == 3) {
                }
                else {
                    if (outgoing_packet_kind[0] == 6) {
                        if (((char)(stored_packets + 4)[the_counter * 0x7f] == 6) &&
                            ((int)(char)(stored_packets + 5)[the_counter * 0x7f] == (unsigned int)(unsigned char)outgoing_packet_kind[1])) {
                            memmove(stored_packets + the_counter * 0x7f, &outgoing_packet, 0x7f);
                            log_network_text("Duplicate FAST packet, replaced");
                            return;
                        }
                    }
                    else if ((outgoing_packet_kind[0] == 2) &&
                        (*(char *)((int)&stored_packets[7] + the_counter * 0x7f) == 'R')) {
                        memmove(stored_packets + the_counter * 0x7f, &outgoing_packet, 0x7f);
                        log_network_text("Duplicate SPEECH packet, replaced");
                    }
                }
                if (memcmp(packet_2, this_source, (unsigned int)network.packet_length) == 0) {
                    log_network_text("Duplicate Stored Packet Prevented");
                    return;
                }
            }
        }
        log_network_text("Store Packet");
        this_source = &outgoing_packet;
        packet_2 = stored_packets + packet_count * 0x7f;
        for (the_counter = 0; the_counter < (int)(unsigned int)network.packet_length; the_counter = the_counter + 1) {
            *packet_2 = *this_source;
            this_source = this_source + 1;
            packet_2 = packet_2 + 1;
        }
        *this_source = 0;
        packet_count = packet_count + 1;
        if (0x14 < packet_count) {
            log_network_text("Packet Bin > 20");
            if (0x14 < packet_count) {
                cull_packets();
            }
            if (99 < packet_count) {
                packet_count = 99;
            }
            if (session_type != 0) {
                race_speed = 8;
                update_race_panel(0x20, 1);
            }
        }
        if (0x1e < packet_count) {
            log_network_text("Packet Bin > 30");
            packet_count = 0;
        }
    packet_function_end:
        ;
    }
}
