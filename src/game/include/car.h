/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Race car records: 39 of them, three for each of the first thirteen teams, in a block of memory
 * the game allocates. The pointer to it is at virtual address 0x00638ba8.
 *
 * Offsets and widths come from the exact code; names from docs/RACE-CAR-STATE.md. A
 * member called field_XXX or unknown_XXX is one whose meaning is not proven yet.
 *
 * Driver orders: 0 none, 1 block cars, 2 let cars pass, 3 brake test, 4 do or die, 5 ease off,
 * 6 hold position, 7 step on it, 8 pace yourself.
 */
#ifndef CAR_H
#define CAR_H

/* cars[].state: what a car is doing. The race pages show R for CAR_OUT, F for CAR_FINISHED and P in the pits. */
#define CAR_RUNNING 8
#define CAR_STARTING 0x0f               /* prepare_session, before a formation lap or race; CAR_RUNNING from the first lane marker */
#define CAR_ON_GRID 0x13                /* back in its grid slot after the formation lap */
#define CAR_OFF_TRACK 0x80              /* slides off after an incident, until it hits something */
#define CAR_OUT 0x82                    /* retired */
#define CAR_SPINNING 0x83               /* turns on the spot for twelve ticks and goes on */
#define CAR_IN_PIT_LANE 0x84
#define CAR_IN_PIT 0x85                 /* at its pit box */
#define CAR_IN_PITS_UNUSED 0x86         /* tested as another way to be in the pits; nothing sets it */
#define CAR_FINISHED 0x87
#define CAR_WRECKED 0x8c                /* stands beside the track for nine ticks, then CAR_OUT */
#define CAR_IN_GARAGE 0x8d              /* practice, qualifying and warm up, between runs */
#define CAR_NOT_IN_SESSION 0x8e
#define CAR_STALLED 0x8f                /* did not leave the grid */
#define CAR_PLAYED_OUT 0x96             /* play_out_race has worked out its race time */

/* cars[].status: the session the car takes part in, as in session_type, or why it does not. */
#define STATUS_ENTERED 0                /* may start */
#define STATUS_PRACTICE 1
#define STATUS_QUALIFYING 2
#define STATUS_RACE 5
#define STATUS_NOT_RUNNING 8            /* from here on the car takes no part */
#define STATUS_DROPPED_OUT 0x14         /* added to the status of a car that retires */
#define STATUS_OUT_OF_QUALIFYING 0x16
#define STATUS_OUT_OF_RACE 0x19
#define STATUS_CANNOT_START 100         /* car_cannot_start: no driver, team absent and so on */

struct tyre_set {
    unsigned char compound;             /* +0x00 */
    unsigned char laps;                 /* +0x01 laps used */
    char condition;                     /* +0x02 percent */
};

struct gear_speed {
    int slowest;                        /* +0x00 at 0 revs */
    int fastest;                        /* +0x04 at 16000 revs */
};

struct car {
    short x;                            /* +0x000 map position */
    short y;                            /* +0x002 */
    short track_position;               /* +0x004 sample index along the lap */
    short state;                        /* +0x006 what the car is doing now; docs/RACE-CAR-STATE.md lists the values */
    short previous_state;               /* +0x008 */
    short heading;                      /* +0x00a */
    short position;                     /* +0x00c running order, 0 leads */
    short speed_step;                   /* +0x00e distance gathered towards the next step */
    short unread_010;                   /* +0x010 its number, 0 or its place; three functions write it */
    short unread_012;                   /* +0x012 put_car_in_garage sets -1 */
    short previous_position;            /* +0x014 compared with position to report places gained and lost */
    unsigned char orders;               /* +0x016 driver orders, listed above */
    char unknown_017;                   /* +0x017 */
    unsigned char hidden;               /* +0x018 1 on the covered stretch of tracks 5 and 15; other cars ignore it */
    short laps_since_pit;               /* +0x01a -1 on entering the pits */
    short laps_left;                    /* +0x01c */
    short lap_target;                   /* +0x01e laps in the session */
    unsigned char lap_limit;            /* +0x020 laps allowed in practice */
    unsigned char lap;                  /* +0x021 laps completed */
    short driver;                       /* +0x022 index in drivers */
    short team;                         /* +0x024 index in teams */
    unsigned char seat;                 /* +0x026 */
    short speed_class;                  /* +0x028 */
    unsigned char unread_02a;           /* +0x02a race_step sets four for each point that quickness is below 4 */
    short unread_02c;                   /* +0x02c only cleared */
    short straight_speed[6];            /* +0x02e from straight_speeds (speed.h) */
    short corner_speed[6];              /* +0x03a from corner_speeds */
    short straight_speed_copy[6];       /* +0x046 set to the same values by FUN_0048a090 */
    short corner_speed_copy[6];         /* +0x052 set to the same values by FUN_0048a090 */
    unsigned char pit_lap[4];           /* +0x05e planned stops; 0xff is unused */
    short lane_offset;                  /* +0x062 */
    short stop_counter;                 /* +0x064 ticks left in the pit stop */
    short lane_target;                  /* +0x066 */
    short blocked_ticks;                /* +0x068 held up behind another car, 5 at most */
    unsigned char spin_ticks;           /* +0x06a the spin ends after 11 */
    short lane_marker;                  /* +0x06c last overtaking marker on the track */
    short pace;                         /* +0x06e "Alter The Car's Speed", the first race slider; 23 is neutral */
    short fuel_mix;                     /* +0x070 23 is neutral; higher burns more fuel */
    short tyre_use;                     /* +0x072 23 is neutral; higher wears the tyres faster */
    short flags;                        /* +0x074 bits: 0x20 set a best lap, 0x200 pit board shown */
    short unread_076;                   /* +0x076 only cleared */
    short pit_request;                  /* +0x078 1 called in, 2 retire the car, 3 ten second penalty */
    short braking;                      /* +0x07a */
    short unread_07c;                   /* +0x07c only cleared */
    char fuel_laps;                     /* +0x07e range left */
    char fuel_capacity;                 /* +0x07f in laps */
    short sample_count;                 /* +0x080 */
    unsigned char lap_speed[280];       /* +0x082 speed samples, this lap */
    unsigned char best_speed[280];      /* +0x19a best lap */
    unsigned char lap_zone[280];        /* +0x2b2 track zones, this lap */
    unsigned char best_zone[280];       /* +0x3ca best lap */
    short lap_hours;                    /* +0x4e2 */
    short lap_minutes;                  /* +0x4e4 */
    short lap_seconds;                  /* +0x4e6 */
    short lap_fraction;                 /* +0x4e8 */
    short race_hours;                   /* +0x4ea */
    short race_minutes;                 /* +0x4ec */
    short race_seconds;                 /* +0x4ee */
    short race_fraction;                /* +0x4f0 */
    short best_hours;                   /* +0x4f2 */
    short best_minutes;                 /* +0x4f4 */
    short best_seconds;                 /* +0x4f6 */
    short best_fraction;                /* +0x4f8 */
    char unknown_4fa[2];                /* +0x4fa */
    short qualifying_minutes;           /* +0x4fc 9999 is no time */
    short qualifying_seconds;           /* +0x4fe */
    short qualifying_fraction;          /* +0x500 */
    short grid_slot;                    /* +0x502 starting position */
    unsigned char best_lap_is_new;      /* +0x504 */
    unsigned char best_lap_number;      /* +0x505 */
    unsigned short unread_506;          /* +0x506 only cleared */
    short pit_x;                        /* +0x508 where the car stands or turns off in the pits */
    short pit_y;                        /* +0x50a */
    char unknown_50c;                   /* +0x50c */
    unsigned char pit_wish;             /* +0x50d how much the driver wants to stop */
    short incident_point;               /* +0x50e track_position where a coming failure happens */
    unsigned char fuel_to_add;          /* +0x510 laps, at the next stop */
    unsigned char tyre_set;             /* +0x511 index in tyres */
    unsigned short stop_time;           /* +0x512 thousandths of a second */
    unsigned char status;               /* +0x514 taking part or why not; docs/DRIVER-SEASON-END.md */
    char unknown_515[2];                /* +0x515 */
    struct tyre_set tyres[8];           /* +0x517 the last one is compound 6, which is always there to fit (fit_new_tyres) */
    short speed;                        /* +0x530 */
    short score;                        /* +0x532 */
    unsigned char gear;                 /* +0x534 0 is first */
    unsigned char top_gear;             /* +0x535 */
    int revs;                           /* +0x536 0 to 16000 within the gear; changes up at 14000 */
    short acceleration;                 /* +0x53a revs gained per step */
    struct gear_speed gear_speeds[7];   /* +0x53c by gear */
    char unknown_574[2];                /* +0x574 */
    short weight;                       /* +0x576 copied from chassis */
    short pit_position;                 /* +0x578 place along the pit lane */
    short pit_progress;                 /* +0x57a ticks along the pit lane, of 190 */
    short time_at_split_1[6];           /* +0x57c lap, hours, minutes, seconds, fraction; lap -1 is none */
    short time_at_split_2[6];           /* +0x588 the same */
    short time_at_line[6];              /* +0x594 the same */
    unsigned char last_split;           /* +0x5a0 FUN_0049a8f0 always leaves 0 */
    unsigned char stability;            /* +0x5a1 */
    short brake_slowdown;               /* +0x5a2 taken off the target speed while braking; grows with the wear */
    short base_brake_slowdown;          /* +0x5a4 the same before any wear, from the car itself (FUN_005235a0) */
    short unread_5a6;                   /* +0x5a6 race_step counts the marked points of the course */
    short told_not_qualifying;          /* +0x5a8 1 once string 0x2702 has been shown */
    short provisional_grid_slot;        /* +0x5aa 9999 is none; compared with grid_slot for strings 0x2705 and 0x2706 */
    char unknown_5ac[4];                /* +0x5ac */
    short reported_minutes;             /* +0x5b0 best lap in the latest qualifying news; 9999 is none */
    short reported_seconds;             /* +0x5b2 */
    short reported_fraction;            /* +0x5b4 */
    char unknown_5b6[2];                /* +0x5b6 */
    short told_beaten_by[39];           /* +0x5b8 by car; 1 once string 0x2703 has been shown */
};

extern struct car *cars;

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int car_padding_0, car_padding_1, car_padding_2, car_padding_3, car_padding_4,
    car_padding_5, car_padding_6, car_padding_7, car_padding_8, car_padding_9,
    car_padding_10, car_padding_11, car_padding_12;

#endif
