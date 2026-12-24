/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004de580.

#include "mail.h"

extern short mail_count[];
int abs();

int next_mail_of_kind(int team, int kind, int start, int step)
{
    int last;
    int the_message;

    last = 0;
    if (step == 1) {
        last = mail_count[team] - 1;
    }
    if (last == start) {
        return -1;
    }
    if (kind < 0) {
        kind = -kind;
    }
    the_message = step + start;
    if (step == 1) {
        for (; the_message <= last; the_message = the_message + 1) {
            if (abs((int)mail[team][the_message].kind) == kind) {
                return the_message;
            }
            else {
            }
        }
    }
    else {
        for (; the_message >= 0; the_message = the_message - 1) {
            if (abs((int)mail[team][the_message].kind) == kind) {
                return the_message;
            }
        }
    }
    return -1;
}
