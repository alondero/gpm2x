/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d8130.

#include "mail.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
int disable_control(int control);
int enable_control(int control, int redraw);
int abs();

void enable_sponsor_reply(int team, int message, unsigned int control)
{
    if ((abs((int)mail[team][message].kind) != 4) || (mail[team][message].values[0] != 0)) {
        disable_control(control);
    }
    else {
        enable_control(control, 0);
    }
}
