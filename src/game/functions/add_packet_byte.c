/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509370.

#include "network_state.h"

extern char *packet_write_point;

void add_packet_byte(char kind)
{
    *packet_write_point = kind;
    packet_write_point++;
    network.packet_length++;
}
