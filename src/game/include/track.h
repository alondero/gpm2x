/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Circuits: 20 records at virtual address 0x006b65f0, saved to disk as one block.
 *
 * Offsets come from the exact code; names from the circuit screens FUN_00442b50 and
 * FUN_004a42c0, and from the real 1995 results that FUN_00438bd0 fills in. A member
 * called field_XX or unknown_XX is one whose meaning is not proven yet.
 */
#ifndef TRACK_H
#define TRACK_H

struct track {
    char name[20];                      /* +0x00 "Circuit Name" */
    short country;                      /* +0x14 index in country_names */
    char unknown_16[2];                 /* +0x16 */
    short lap_record_minutes;           /* +0x18 "Race Lap Record" */
    short lap_record_seconds;           /* +0x1a */
    short lap_record_fraction;          /* +0x1c thousandths */
    char lap_record_driver[20];         /* +0x1e */
    char last_winner[20];               /* +0x32 "Previous Winner" */
    char last_winning_team[20];         /* +0x46 "Winning Team" */
    short tyre_pressure;                /* +0x5a best setting, on the scale of FUN_00457d80 (FUN_004e2aa0) */
    char unknown_5c[2];                 /* +0x5c */
    short qualifying_record_minutes;    /* +0x5e "Qualifying Lap Record" */
    short qualifying_record_seconds;    /* +0x60 */
    short qualifying_record_fraction;   /* +0x62 */
    char qualifying_record_driver[20];  /* +0x64 */
    unsigned char laps;                 /* +0x78 in the race */
    unsigned char pit_lap[4];           /* +0x79 planned stops, copied to each car by FUN_0048a090 */
    unsigned char pole_minutes;         /* +0x7d pole position time of the last race */
    unsigned char pole_seconds;         /* +0x7e */
    unsigned short pole_fraction;       /* +0x80 */
    unsigned char race_hours;           /* +0x82 winner's time in the last race */
    unsigned char race_minutes;         /* +0x83 */
    unsigned char race_seconds;         /* +0x84 */
    unsigned short race_fraction;       /* +0x86 */
    short unread_88;                    /* +0x88 500 for every track (set_up_tracks) */
    unsigned short lap_length;          /* +0x8a FUN_00488930 divides it by the number of track points */
    unsigned char fastest_lap_minutes;  /* +0x8c fastest lap of the last race */
    unsigned char fastest_lap_seconds;  /* +0x8d */
    unsigned short fastest_lap_fraction; /* +0x8e */
    char pit_box_side_step;             /* +0x90 how far beside the pit lane a car stops (pit_stop_step) */
    unsigned char wing_angle;           /* +0x91 best front wing setting (FUN_004e2bd0) */
    unsigned char rain_likely;          /* +0x92 not zero raises the chance of rain (FUN_00480090) */
    unsigned char suspension;           /* +0x93 best suspension setting (FUN_004d1cb0) */
};

extern struct track tracks[20];
extern struct track current_track;
extern struct track session_track;

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int track_padding_0, track_padding_1, track_padding_2, track_padding_3, track_padding_4,
    track_padding_5, track_padding_6, track_padding_7, track_padding_8, track_padding_9,
    track_padding_10, track_padding_11, track_padding_12;

#endif
