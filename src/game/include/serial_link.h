/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The serial link of this computer: one record of 0x8a6 bytes that start_link (0x005048f0) allocates and
 * network.app points at.
 *
 * Its size and the place of every member that start_link sets are those of TTYINFO in the terminal sample of
 * Microsoft's Win32 development kit: a screen of 80 by 25 letters, a LOGFONT of 60 bytes and two OVERLAPPED
 * records. Members carry the meaning they have there. The game added port, which it uses after the start.
 */
#ifndef SERIAL_LINK_H
#define SERIAL_LINK_H

/* A port of the serial library (0x0053a060 and on). It carries its own functions; their first argument is the port. */
struct serial_port {
    char unknown_00[12];                /* +0x00 */
    int status;                         /* +0x0c below 0 after an error (read_serial_port) */
    char unknown_10[8];                 /* +0x10 */
    unsigned int count;                 /* +0x18 bytes that the last read or write moved */
    char unknown_1c[8];                 /* +0x1c */
    int (__fastcall *write_byte)(struct serial_port *, int); /* +0x24 */
    char unknown_28[44];                /* +0x28 */
    int (__fastcall *before_packet)(struct serial_port *); /* +0x54 write_link_packet calls it before each packet */
    int (__fastcall *write)(struct serial_port *, char *, int); /* +0x58 */
    int (__fastcall *read)(struct serial_port *, char *, int); /* +0x5c */
};

struct overlapped {
    int internal;                       /* +0x00 */
    int internal_high;                  /* +0x04 */
    int offset;                         /* +0x08 */
    int offset_high;                    /* +0x0c */
    int event;                          /* +0x10 */
};

struct serial_link {
    int device;                         /* +0x000 */
    unsigned char port_number;          /* +0x004 */
    char screen[2000];                  /* +0x005 80 by 25 letters */
    int is_connected;                   /* +0x7d6 */
    int uses_xon_xoff;                  /* +0x7da */
    int local_echo;                     /* +0x7de */
    int new_line;                       /* +0x7e2 */
    int auto_wrap;                      /* +0x7e6 */
    int use_receive_event;              /* +0x7ea */
    int display_errors;                 /* +0x7ee */
    unsigned char data_bits;            /* +0x7f2 */
    unsigned char flow_control;         /* +0x7f3 */
    unsigned char parity;               /* +0x7f4 the letter N */
    unsigned char stop_bits;            /* +0x7f5 */
    unsigned short speed;               /* +0x7f6 */
    unsigned short cursor_state;        /* +0x7f8 */
    int font;                           /* +0x7fa */
    char font_description[60];          /* +0x7fe LOGFONT */
    int text_colour;                    /* +0x83a */
    int width;                          /* +0x83e */
    int height;                         /* +0x842 */
    int scroll_x;                       /* +0x846 */
    int scroll_y;                       /* +0x84a */
    int offset_x;                       /* +0x84e */
    int offset_y;                       /* +0x852 */
    int column;                         /* +0x856 */
    int row;                            /* +0x85a */
    int letter_width;                   /* +0x85e */
    int letter_height;                  /* +0x862 */
    struct serial_port *port;           /* +0x866 */
    int post_event;                     /* +0x86a */
    int watch_thread;                   /* +0x86e */
    int watch_event;                    /* +0x872 */
    int window;                         /* +0x876 main_window */
    int thread_id;                      /* +0x87a */
    struct overlapped writing;          /* +0x87e */
    struct overlapped reading;          /* +0x892 */
};

#endif
