/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004de6b0.

#include "mail.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern short mail_count[];

void remove_deleted_mail(int team)
{
    int the_message;
    int message;

    message = 0;
    for (the_message = 0; mail_count[team] > the_message; the_message++) {
        if (((short (*)[21])(mail[team]))[the_message][0] >= 0) {
            mail[team][message] = mail[team][the_message];
            message++;
        }
    }
    mail_count[team] = message;
}
