/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Queues of things to show during a session.
 *
 * tv_events at virtual address 0x0066dea0 waits for the TV report (FUN_005209f0 adds, FUN_00517340 takes).
 * two_cars_messages at 0x0067da2e waits for the two-car page (FUN_0052e550 and FUN_0052e690 add,
 * FUN_0052e910 shows the newest). race_events at 0x0054dfe0 is kept for the news after the race
 * (FUN_0051dff0 adds, FUN_0051e0a0 reports).
 */
#ifndef COVERAGE_H
#define COVERAGE_H

struct tv_event {
    int kind;                           /* +0x00 */
    int car;                            /* +0x04 index in cars; -1 is none */
    int other_car;                      /* +0x08 index in cars; -1 is none */
    int unknown_0c;                     /* +0x0c */
};

struct two_cars_message {
    short kind;                         /* +0x00 strings 0x3ad3 onwards; 0xb is the weather, 0xe a film */
    short car;                          /* +0x02 */
    short other_car;                    /* +0x04 */
    short tick;                         /* +0x06 race_ticks when it was added */
    short unknown_08;                   /* +0x08 */
};

struct race_event {
    int kind;                           /* +0x00 1 sends news 0x15 and mail 9 */
    int driver;                         /* +0x04 index in drivers */
    int other_subject;                  /* +0x08 */
    int action;                         /* +0x0c */
};

extern struct tv_event tv_events[100];
extern struct two_cars_message two_cars_messages[20];
extern struct race_event race_events[20];

#endif
