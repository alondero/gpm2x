/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Results and times of a session: six tables with two kinds of row.
 *
 * race_results is 39 records at virtual address 0x0066dc40; the save file writes all 0x222 bytes. The podium
 * screen FUN_004a7c00 reads the first three rows of race_finishers, and the result screens FUN_004e8710 and
 * FUN_004eb900 read race_results. Both have rows in finishing order.
 *
 * race_finishers at 0x0069cbb0, qualifying_times at 0x006b1ca0 and fastest_pit_times at 0x0069cf30 are 30 records
 * and the number of rows in use: the save file, the network and add_race_time (FUN_00522da0) treat all 0x30e bytes
 * as one. record_race_result (FUN_004c5be0) copies race_finishers to race_results and turns the four time members
 * into thousandths of a second. qualifying_times is in order of time.
 *
 * race_times at 0x00651250 and last_lap_times at 0x00638810 have a row for each of the 39 cars, in the order of
 * cars; FUN_004972e0 fills them when a car ends a lap.
 */
#ifndef RESULT_H
#define RESULT_H

/* Places in the time of a struct race_result. */
#define HOURS 0
#define MINUTES 1
#define SECONDS 2
#define FRACTION 3                      /* thousandths of a second */

struct race_result {
    short driver;                       /* +0x00 index in drivers */
    short team;                         /* +0x02 index in teams; -1 ends the list */
    short laps;                         /* +0x04 laps completed */
    short time[4];                      /* +0x06 HOURS, MINUTES, SECONDS, FRACTION */
};

struct finisher {
    short car;                          /* +0x00 index in cars */
    short driver;                       /* +0x02 index in drivers */
    short team;                         /* +0x04 index in teams */
    short hours;                        /* +0x06 */
    short minutes;                      /* +0x08 */
    short seconds;                      /* +0x0a */
    short fraction;                     /* +0x0c thousandths of a second */
    short laps;                         /* +0x0e laps completed */
    short unread_10;                    /* +0x10 remove_failed_qualifiers clears it */
    short qualified;                    /* +0x12 1 fast enough, 2 too slow for the race, 0 no time yet (mark_qualifiers) */
    char unknown_14[6];                 /* +0x14 */
};

struct finisher_list {
    struct finisher rows[30];           /* +0x000 */
    short count;                        /* +0x30c rows in use */
};

extern struct race_result race_results[39];
extern struct finisher_list race_finishers;
extern struct finisher_list qualifying_times;
extern struct finisher_list fastest_pit_times;
extern struct race_result race_times[39];
extern struct race_result last_lap_times[39];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int result_padding_0, result_padding_1, result_padding_2, result_padding_3, result_padding_4,
    result_padding_5, result_padding_6, result_padding_7;

#endif
