/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051dff0.

#include "coverage.h"

extern unsigned char race_event_count;
int memset();

void keep_race_event(int a, int b, int c, int d)
{
    if (a == 0) {
        race_event_count = 0;
        memset(&race_events[0], 0, 0x140);
    } else {
        race_events[(unsigned char)race_event_count].kind = a;
        race_events[(unsigned char)race_event_count].driver = b;
        race_events[(unsigned char)race_event_count].other_subject = c;
        race_events[(unsigned char)race_event_count].action = d;
        race_event_count++;
        if ((unsigned char)race_event_count >= 0x14) {
            race_event_count = 0;
        }
    }
}
