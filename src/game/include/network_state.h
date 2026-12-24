/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The network game that this computer takes part in: one packed structure at virtual address 0x0057b2c0.
 *
 * Two things in the exact code show that these are members and not variables of their own. The integers from
 * +0x0a on are not at multiples of four, where the compiler puts every separate integer. And in comparisons with
 * a local, player and players are the second operand in all 51 places, as members always are; the compiler puts a
 * separate variable on either side (docs/MATCHING.md, "Where the operand order comes from").
 *
 * The tables of the other players and computers are in network.h.
 */
#ifndef NETWORK_STATE_H
#define NETWORK_STATE_H

struct network_state {
    int window;                         /* +0x00 owns the link play dialogs (FUN_005048f0) */
    int instance;                       /* +0x04 application instance for the dialogs */
    char unread_flag;                   /* +0x08 set and cleared by functions nothing calls */
    int app;                            /* +0x0a structure of the network library */
    int title;                          /* +0x0e title of the chat window and the dialogs */
    int chat_window;                    /* +0x12 class ChatClass (create_chat_window) */
    int log_list;                       /* +0x16 list box that log_network_text adds lines to */
    int chat_edit_box;                  /* +0x1a send_chat_line reads and clears it */
    int chat_send_button;               /* +0x1e */
    int old_edit_proc;                  /* +0x22 register_chat_classes keeps it for CallWindowProcA */
    int player;                         /* +0x26 the player at this computer; 0 is the host */
    int players;                        /* +0x2a number of players */
    int mode;                           /* +0x2e not zero in a network game */
    int (*event_handler)();             /* +0x32 first function of set_link_handlers */
    int (*packet_handler)();            /* +0x36 takes each packet that arrives (FUN_00506700) */
    int (*extra_handler)();             /* +0x3a third function of set_link_handlers */
    unsigned char packet_length;        /* +0x3e add_packet_byte adds one; write_link_packet */
};

extern struct network_state network;

#endif
