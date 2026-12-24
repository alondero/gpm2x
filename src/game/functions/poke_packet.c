/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535380.

extern int packet_topic;
extern int poked_packet;
extern int dde_conversation;
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);

void poke_packet(int unused_machine, int data, int size)
{
    if (data == 0 || size == 0) {
        return;
    }
    if (packet_topic != 0) {
        DdeClientTransaction(data, size, dde_conversation, packet_topic, 1, 0x4090, -1, 0);
        poked_packet = 1;
    }
}
