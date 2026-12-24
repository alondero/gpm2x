/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Times of every lap, 90 laps for each of the 39 cars.
 *
 * lap_times at virtual address 0x0066e540 holds the time of the lap itself; the lap times page shows it
 * with "(S)" for the first lap, "(P)" for a lap with a stop and "Total time:" below. race_time_at_lap at 0x00662c80 holds the
 * race time when the lap ended. FUN_004972e0 fills both at the line; the race file saves 0xa488 bytes of each.
 * best_laps at 0x00638a40 is saved with the race as 0x138 bytes (FUN_0050cc30).
 */
#ifndef LAP_H
#define LAP_H

struct lap_time {
    short lap;                          /* +0x00 in a split time; 0 in a gap, -1 when it cannot be told */
    short hours;                        /* +0x02 */
    short minutes;                      /* +0x04 */
    short seconds;                      /* +0x06 */
    short fraction;                     /* +0x08 thousandths of a second */
    char unread_0a;                     /* +0x0a the lap times page clears it */
    unsigned char is_clean;             /* +0x0b 0 for the first lap and a lap with a stop; in a gap 1 when the first car is ahead (gap_between_cars) */
};

struct best_lap {
    short minutes;                      /* +0x00 9999 is none */
    short seconds;                      /* +0x02 */
    short fraction;                     /* +0x04 thousandths of a second */
    short lap;                          /* +0x06 copied from cars[].best_lap_number */
};

extern struct lap_time lap_times[39][90];
extern struct lap_time race_time_at_lap[39][90];
extern struct best_lap best_laps[39];

#endif
