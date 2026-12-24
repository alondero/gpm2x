/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Network games: up to four players and the computers they play on.
 *
 * link_players holds 0x22 bytes each at virtual address 0x00589f00. FUN_0044d410 sends all 0x88 bytes.
 * link_machines holds 0x46 bytes each at 0x0054ccb0. The host sends all 0x118 bytes (FUN_00534030).
 */
#ifndef NETWORK_H
#define NETWORK_H

struct link_player {
    unsigned char is_host;              /* +0x00 1 for the player who set up the game */
    short number;                       /* +0x02 its index in this table */
    char name[20];                      /* +0x04 computer name, then team name once the game starts */
    short serial_speed;                 /* +0x18 connect_to_player sets it to 19200; nothing reads it */
    short serial_port;                  /* +0x1a the same with 2 */
    int connection;                     /* +0x1c DirectPlay player id */
    unsigned char difficulty;           /* +0x20 copied to teams[].difficulty */
    unsigned char team;                 /* +0x21 index in teams */
};

struct link_machine {
    char name[20];                      /* +0x00 computer name; empty when the place is free */
    int conversation;                   /* +0x14 Windows DDE (dynamic data exchange) conversation */
    char team_name[40];                 /* +0x18 compared with team_names */
    unsigned char player;               /* +0x40 becomes network_player on that computer */
    short difficulty;                   /* +0x42 copied to teams[].difficulty */
    short team;                         /* +0x44 index in teams */
};

extern struct link_player link_players[4];
extern struct link_machine link_machines[4];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int network_padding_0, network_padding_1, network_padding_2, network_padding_3, network_padding_4,
    network_padding_5, network_padding_6, network_padding_7, network_padding_8, network_padding_9,
    network_padding_10, network_padding_11, network_padding_12;

#endif
