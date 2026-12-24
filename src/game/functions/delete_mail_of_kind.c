/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d8450.

#include "mail.h"

extern short mail_count[];
int remove_deleted_mail(int team);
int abs();

void delete_mail_of_kind(unsigned int team, int kind)
{
    int message;

    for (message = 0; message < mail_count[team]; message = message + 1) {
        if (abs((int)mail[team][message].kind) == kind) {
            mail[team][message].kind = -abs((int)mail[team][message].kind);
        }
    }
    remove_deleted_mail(team);
}
