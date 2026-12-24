/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d65c0.

#include "message_type.h"

void send_packet();
void close_tag_page();

void tag_page_action()
{
    int data;

    data = 4;
    send_packet(MSG_TAG_INPUT, 0, TO_OTHERS, 0, &data, 4);
    close_tag_page();
}
