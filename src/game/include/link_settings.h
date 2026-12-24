/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* How this computer plays against others: one block of 0x13a bytes at virtual address 0x0054e6c0.
 *
 * read_link_settings (0x00503d30) and write_link_settings (0x00503f90) keep most of it under [NETWORK] in
 * GPM2MICP.INI. connect_to_player (0x005030d0) copies all of it, which gives its size.
 */
#ifndef LINK_SETTINGS_H
#define LINK_SETTINGS_H

struct link_settings {
    int kind;                           /* +0x000 TYPE: 1 modem, 2 network on the link play panel */
    int serial_port;                    /* +0x004 COM: radio buttons Com 1 to Com 4, from 0 */
    int serial_speed;                   /* +0x008 BAUD: 9600 to 28800 */
    int serial_speed_choice;            /* +0x00c radio button of the Baud Rate box that belongs to serial_speed */
    int serial_parity;                  /* +0x010 start_link sets it to the letter N */
    int serial_data_bits;               /* +0x014 */
    int serial_stop_bits;               /* +0x018 */
    int unread_01c;                     /* +0x01c connect_to_player writes it in its copy; nothing reads it */
    char phone[20];                     /* +0x020 PHONE */
    char folder[200];                   /* +0x034 PATH: where the computers share files; empty when they cannot */
    char master_computer[54];           /* +0x0fc MASTER: computer to join, 50 characters read */
    int service_kind;                   /* +0x132 0 modem, 1 serial, 2 IPX, 3 TCP */
    int file_block_size;                /* +0x136 send_file; 30000 or what DirectPlay allows */
};

extern struct link_settings link_settings;

#endif
