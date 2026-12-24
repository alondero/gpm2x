/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The message of Windows DirectPlay (DPMSG_CREATEPLAYERORGROUP) when a player joins. The first three members are the
 * same in the message for a player who leaves. direct_play_system_message (0x00538f30) takes both.
 */
#ifndef DIRECT_PLAY_H
#define DIRECT_PLAY_H

struct direct_play_message {
    int type;                           /* +0x00 3 joined, 5 left, 0x31 connection lost */
    int player_type;                    /* +0x04 */
    int player;                         /* +0x08 becomes link_players[].connection */
    int data;                           /* +0x0c */
    int data_size;                      /* +0x10 */
    int name_size;                      /* +0x14 DPNAME starts here */
    int name_flags;                     /* +0x18 */
    int short_name;                     /* +0x1c */
    int long_name;                      /* +0x20 address of the name shown to the other players */
};

#endif
