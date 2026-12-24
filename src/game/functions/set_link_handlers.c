/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00506700.


#include "network_state.h"

void set_link_handlers(int event_handler, int packet_handler, int extra_handler)
{
    network.packet_handler = packet_handler;
    network.event_handler = event_handler;
    network.extra_handler = extra_handler;
}
