/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Mail: 70 messages of 0x2a bytes for each of 13 teams at virtual address 0x005beb90.
 *
 * send_mail (0x004de2e0) appends a message and mail_count says how many each team holds.
 * draw_mail_message (0x004d85a0) turns the kind and values into text.
 */
#ifndef MAIL_H
#define MAIL_H

struct mail_message {
    short kind;                         /* +0x00 negative once the player marks it for deletion */
    int values[10];                     /* +0x02 depend on kind; -1 ends them */
};

extern struct mail_message mail[13][70];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int mail_padding_0, mail_padding_1, mail_padding_2, mail_padding_3, mail_padding_4,
    mail_padding_5, mail_padding_6, mail_padding_7, mail_padding_8, mail_padding_9,
    mail_padding_10, mail_padding_11, mail_padding_12, mail_padding_13, mail_padding_14;

#endif
