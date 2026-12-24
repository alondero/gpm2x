/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* What a computer that joins sends to the host with "PLAYER_READY": 63 bytes at virtual address 0x0054b990.
 *
 * join_game_dialog (0x00536360) sends it and dde_callback (0x00534030) reads it on the host.
 */
#ifndef PLAYER_READY_H
#define PLAYER_READY_H

struct player_ready {
    char computer[50];                  /* +0x00 name of the computer that joins */
    int team;                           /* +0x32 index in teams */
    int difficulty;                     /* +0x36 */
    char unknown_3a[5];                 /* +0x3a */
};

extern struct player_ready player_ready;

#endif
