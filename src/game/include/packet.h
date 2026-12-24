/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The header in front of every message of a network game: 18 bytes, sent as they are.
 *
 * send_packet (0x00506c40) fills it, link_event (0x005072d0) reads it on the other side and gives everything it
 * does not know to receive_game_packet (0x004fceb0). The data of the message follows directly.
 */
#ifndef PACKET_H
#define PACKET_H

struct packet_header {
    unsigned char mark;                 /* +0x00 0x1f in what is sent, 1 in the note with type 12 */
    char unread_01;                     /* +0x01 start_network_game sets it to 0; nothing reads it */
    int type;                           /* +0x02 the number given to send_packet; 12 notes that a packet has gone out */
    int size;                           /* +0x06 bytes of data behind the header */
    int player;                         /* +0x0a who sent it */
    int value;                          /* +0x0e type 12: the type that went out; type 0x16: player and players << 8 */
};

#endif
