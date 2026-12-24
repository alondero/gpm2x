/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The three cars each team owns: the table at virtual address 0x006b4780, by team and seat.
 *
 * Offsets come from the exact code; names from the set-up screens (FUN_0046ac90,
 * FUN_00455db0), the mechanic's advice (FUN_004e1190) and docs/CAR-COMPONENTS.md. A
 * member called field_XX or unknown_XX is one whose meaning is not proven yet.
 */
#ifndef CHASSIS_H
#define CHASSIS_H

struct wing_error {
    short top_speed;                    /* +0x00 0 or less; also counts wings that differ by more than 20 */
    short cornering;                    /* +0x02 0 or less */
};                                      /* wing_error returns one by value */

struct chassis {
    unsigned char part[19];             /* +0x00 part number fitted, by component */
    unsigned short driver_aids;         /* +0x14 bits */
    short front_wing;                   /* +0x16 0 to 90 */
    short rear_wing;                    /* +0x18 0 to 90 */
    short tyre_pressure;                /* +0x1a compared in FUN_004e2aa0 */
    short gear_ratio[7];                /* +0x1c */
    short gears;                        /* +0x2a */
    short brake_balance;                /* +0x2c compared in FUN_004e2630 */
    short condition[19];                /* +0x2e percent, by component */
    char unknown_54[2];                 /* +0x54 */
    unsigned char laps_used[20];        /* +0x56 by component, laps since it was fitted; 0 brings "%s needs testing." */
    char name[8];                       /* +0x6a two letters, a year of two digits and a number (fn_00430bb0) */
    short centre_of_gravity;            /* +0x72 */
    short weight;                       /* +0x74 FUN_00459eb0 */
    short ballast;                      /* +0x76 */
    char unknown_78[2];                 /* +0x78 */
    short season_built;                 /* +0x7a -1 is no car */
    short corner_penalty;               /* +0x7c grows with faults in brakes, tyres, wings and balance (work_out_performance) */
    short air_penalty;                  /* +0x7e the lowest has "the best aerodynamics"; grows with worn or old parts */
    short acceleration;                 /* +0x80 */
    short top_speed;                    /* +0x82 a hundred to a unit of straight_speeds */
    int set_up_faults;                  /* +0x84 bits: 1 old car, 4 and 8 tyre pressure too low or high, 0x800 suspension */
    unsigned char engine_fitted;        /* +0x88 */
    unsigned char suspension[4];        /* +0x89 */
    unsigned char suspension_error;     /* +0x8d steps away from the ideal setting, all four added up (work_out_performance) */
    char unknown_8e[2];                 /* +0x8e */
};

extern struct chassis chassis[15][3];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int chassis_padding_0, chassis_padding_1, chassis_padding_2, chassis_padding_3, chassis_padding_4,
    chassis_padding_5, chassis_padding_6, chassis_padding_7, chassis_padding_8, chassis_padding_9,
    chassis_padding_10, chassis_padding_11, chassis_padding_12, chassis_padding_13;

#endif
