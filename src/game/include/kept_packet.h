/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Packets that stay in memory until every player has answered: five records at virtual address 0x0055d430.
 *
 * find_free_packet_place (0x00504c20) looks through all five; link_event (0x005072d0) counts the answers and
 * release_kept_packet (0x00504bb0) frees the memory after the last one.
 */
#ifndef KEPT_PACKET_H
#define KEPT_PACKET_H

struct kept_packet {
    int is_used;                        /* +0x00 */
    char unknown_04[8];                 /* +0x04 */
    int waiting;                        /* +0x0c players that have not answered */
    char unknown_10[4];                 /* +0x10 */
    char answered[4];                   /* +0x14 one byte for each player */
    char unknown_18[4];                 /* +0x18 */
    int memory;                         /* +0x1c GlobalFree */
    char unknown_20;                    /* +0x20 */
    unsigned char flags;                /* +0x21 bit 0 closes the dialog when all have answered */
    char unknown_22[16];                /* +0x22 */
};

extern struct kept_packet kept_packets[5];

#endif
