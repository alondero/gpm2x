/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e4860.

#include "team.h"

unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);

void send_test_mail(void)
{
    send_mail(0, 0, 1, 3, 0, 0xffffffff);
    send_mail(0, 0, 1, 3, 1, 0xffffffff);
    send_mail(0, 0, 1, 1, 0xffffffff);
    send_mail(0, 0, 1, 2, 10, 0xffffffff);
    send_mail(0, 0, 1, 4, 2, 0xffffffff);
    send_mail(0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0xffffffff);
    send_mail(0, 0, 1, 5, 1, 0, 0xffffffff);
    send_mail(0, 0, 1, 5, 1, 0xc, 0xffffffff);
    send_mail(0, 0, 3, 0, 0, 100, 0);
    send_mail(0, 0, 4, 0, 1, 0, 0);
    send_mail(0, 0, 4, 1, 2, 0, 0);
    send_mail(0, 0, 5, 0x14, 0, 0, 0, 0xffffffff);
    send_mail(0, 0, 5, 0x15, 0, 0, 0, 0xffffffff);
    send_mail(0, 0, 6, 1, 0, 0, 0, 0xffffffff);
    send_mail(0, 0, 6, 0, 0, 0, 0, 0xffffffff);
    send_mail(0, 0, 7, 0, 1, 0xffffffff);
    send_mail(0, 0, 7, 0, 0xff, 0xffffffff);
    send_mail(0, 0, 8, 0, 0, 0xffffffff);
    send_mail(0, 0, 8, 1, 0, 0xffffffff);
    send_mail(0, 0, 8, 2, 0, 0xffffffff);
    send_mail(0, 0, 9, 0, 1, 0xffffffff);
    send_mail(0, 0, 9, 0, 100, 0xffffffff);
    send_mail(0, 0, 9, 0, 0, 0xffffffff);
    send_mail(0, 0, 10, 0, 0, 0xffffffff);
    send_mail(0, 0, 10, 10, 0x32, 0xffffffff);
    send_mail(0, 0, 10, 0x14, 0x14, 0xffffffff);
    send_mail(0, 0, 0xb, 1000, 0, 0xffffffff);
    send_mail(0, 0, 0xc, 0xff, 0xff, 0xff, 0xffffffff);
    send_mail(0, 0, 0xe, 0, 0, 0xffffffff);
    send_mail(0, 0, 0xe, 1, 0, 0xffffffff);
    send_mail(0, 0, 0xe, 2, 0, 0xffffffff);
    send_mail(0, 0, 0xe, 3, 0, 0xffffffff);
    send_mail(0, 0, 0xe, 4, 0, 0xffffffff);
    send_mail(0, 0, 0xe, 5, 0, 0xffffffff);
    send_mail(0, 0, 0xe, 6, 0, 0xffffffff);
    send_mail(0, 0, 0xe, 7, 0, 0xffffffff);
    if (4 < teams[0].security_adviser) {
        teams[0].security_adviser = 3;
    }
}
