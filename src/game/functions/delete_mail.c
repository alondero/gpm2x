/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d8530.

#include "mail.h"

int remove_deleted_mail(int team);
int abs();

void delete_mail(int team, int message)
{
    *(short *)((unsigned char *)&mail[0][0].kind + message * 0x2a + team * 0xb7c) = -abs((int)mail[team][message].kind);
    remove_deleted_mail(team);
}
