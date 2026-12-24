/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The state of a ZMODEM file transfer, a structure of the serial library.
 *
 * The library passes its address to show_transfer_progress (0x005079b0). Only the two members with a name are proven:
 * the dialog shows them as "Progress (bytes): %ld of %ld".
 */
#ifndef ZMODEM_H
#define ZMODEM_H

struct zmodem_transfer {
    int unknown_00[3];                  /* +0x00 */
    int bytes_done;                     /* +0x0c */
    int file_size;                      /* +0x10 */
    int unknown_14[7];                  /* +0x14 */
    int unread_30;                      /* +0x30 */
    int unknown_34;                     /* +0x34 */
    int unread_38;                      /* +0x38 */
    int unknown_3c;                     /* +0x3c */
    int unread_40;                      /* +0x40 */
    int unknown_44[2];                  /* +0x44 */
    int unread_4c;                      /* +0x4c */
    char unknown_50[10];                /* +0x50 */
    char unread_5a;                     /* +0x5a */
};

#endif
