/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Speed of each car on the straights and in the corners, in miles an hour.
 *
 * Two tables of 14 teams x 3 seats at virtual addresses 0x006907e0 and 0x00680f90, saved with the race
 * as 0x1f8 bytes each (FUN_004b07f0). The wind tunnel works out the first of the six speeds of a car and
 * shows it as "Straights:" and "Corners:"; FUN_0050c2f0 copies all six into cars. What the other five
 * stand for is not proven.
 */
#ifndef SPEED_H
#define SPEED_H

struct car_speeds {
    short speed[6];                     /* +0x00 */
};

extern struct car_speeds straight_speeds[14][3];
extern struct car_speeds corner_speeds[14][3];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int speed_padding_0, speed_padding_1, speed_padding_2, speed_padding_3, speed_padding_4,
    speed_padding_5, speed_padding_6, speed_padding_7, speed_padding_8, speed_padding_9,
    speed_padding_10, speed_padding_11, speed_padding_12, speed_padding_13;

#endif
