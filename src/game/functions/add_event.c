/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c3c40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "event.h"
#include "team.h"

#include <stdarg.h>

extern unsigned char event_count;
extern unsigned int events_to_run;

void add_event(unsigned char kind, unsigned char team, unsigned char next, ...)
{
    unsigned char count_5;
    va_list arguments;
    unsigned int the_event;
    int value;

    count_5 = 0;
    the_event = (unsigned int)event_count;
    if (teams[(unsigned int)team].control != 1) {
    }
    else {
        events[the_event].kind = kind;
        events[the_event].team = team;
        events[the_event].next = next;
        va_start(arguments, next);
        do {
            value = va_arg(arguments, int);
            events[the_event].values[(unsigned int)count_5] = value;
            count_5++;
        } while ((value != -1) && ((unsigned int)count_5 < 10));
        va_end(arguments);
        events_to_run = events_to_run + 1;
        event_count++;
    }
}
