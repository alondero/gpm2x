/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The data of MSG_FAILED_TO_QUALIFY: rows of eight bytes that draw_failed_to_qualify_page (0x004aa220) sends and
 * show_received_failures (0x00530fa0) reads.
 *
 * Row 0 holds the slowest allowed time and, in driver, how many cars follow; row 1 the fastest time. Each car takes
 * two rows: how much it was too slow, then its own time.
 */
#ifndef FAILED_QUALIFIER_H
#define FAILED_QUALIFIER_H

struct failed_qualifier {
    unsigned char driver;               /* +0x00 index in drivers */
    unsigned char team;                 /* +0x01 index in teams */
    char unused;                        /* +0x02 */
    char colour;                        /* +0x03 text_colour of the row */
    unsigned char minutes;              /* +0x04 */
    unsigned char seconds;              /* +0x05 */
    short fraction;                     /* +0x06 thousandths of a second */
};

#endif
