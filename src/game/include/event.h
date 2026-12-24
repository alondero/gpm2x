/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Event queue: the screens and season steps between two races (docs/CALENDAR-SEASON-LIMIT.md).
 *
 * 80 records of 0x2c bytes at virtual address 0x005ca180. add_event (0x004c3c40) appends one,
 * next_event (0x004c3df0) opens the screen of the next one, and event_index is the one in use.
 */
#ifndef EVENT_H
#define EVENT_H

struct event {
    unsigned char kind;                 /* +0x00 next_event has a case for each */
    unsigned char team;                 /* +0x01 index in teams; becomes player_team */
    unsigned char next;                 /* +0x02 of the last record: 0 main page, 1 race announcement or career end */
    int values[10];                     /* +0x04 depend on kind; -1 ends them */
};

extern struct event events[80];

#endif
