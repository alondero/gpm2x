/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Driver records: the table at virtual address 0x006adb20.
 *
 * Offsets come from the exact code; names from docs/DRIVER-SEASON-END.md, the driver
 * profile screen FUN_004134c0 and the developer page FUN_004d3a40. A member called
 * field_XX or unknown_XX is one whose meaning is not proven yet.
 */
#ifndef DRIVER_H
#define DRIVER_H

struct driver {
    char id;                            /* +0x00 */
    unsigned char team;                 /* +0x01 14 is a free agent */
    unsigned char seat;                 /* +0x02 */
    int salary;                         /* +0x04 */
    unsigned char contract_races;       /* +0x08 "Contract length" */
    unsigned char contract_races_left;  /* +0x09 */
    unsigned char age;                  /* +0x0a */
    char character;                     /* +0x0b twelve attributes, 0 to 4 */
    char quickness;                     /* +0x0c */
    char reliability;                   /* +0x0d */
    char wet_weather;                   /* +0x0e */
    char stamina;                       /* +0x0f */
    char intelligence;                  /* +0x10 */
    char ambition;                      /* +0x11 */
    char luck;                          /* +0x12 */
    char leadership;                    /* +0x13 */
    char experience;                    /* +0x14 */
    char overtaking;                    /* +0x15 */
    char morale;                        /* +0x16 */
    int race_bonus;                     /* +0x18 */
    int championship_bonus;             /* +0x1c */
    unsigned short races;               /* +0x20 career totals */
    unsigned short wins;                /* +0x22 */
    unsigned short points;              /* +0x24 */
    unsigned short poles;               /* +0x26 */
    unsigned short fastest_laps;        /* +0x28 */
    unsigned short points_finishes;     /* +0x2a */
    int asking_price;                   /* +0x2c salary talks start from it; for a driver who pays, what they bring */
    unsigned char pays_to_drive;        /* +0x30 1 brings "Income" and takes no salary */
    unsigned char last_season_races;    /* +0x31 */
    unsigned char season_races;         /* +0x32 */
    unsigned char season_poles;         /* +0x33 */
    unsigned char unread_34;            /* +0x34 reset_game_data clears it */
    unsigned char unread_35;            /* +0x35 the same */
    unsigned char unread_36;            /* +0x36 the same */
    unsigned char season_wins;          /* +0x37 */
    unsigned char position;             /* +0x38 in the championship, 0 leads */
    unsigned short season_points;       /* +0x3a */
    unsigned char result[17];           /* +0x3c by race; 0xff is none */
    unsigned char race_points[17];      /* +0x4d by race; championship points */
    unsigned char latest_points;        /* +0x5e points from the latest race */
    unsigned char latest_position;      /* +0x5f in the latest race; 0 won, 0xff is none */
    unsigned char last_position;        /* +0x60 championship position in the previous season */
    unsigned short last_season_points;  /* +0x62 */
    unsigned char championships;        /* +0x64 */
    unsigned char fame;                 /* +0x65 "Fame rating" in the developers' driver dialog */
    char unknown_66;                    /* +0x66 */
    unsigned char unread_67;            /* +0x67 reset_game_data sets the number of the driver modulo 20 */
    unsigned char helmet;               /* +0x68 picture in helm1.edy (FUN_00414580) */
    unsigned char country;              /* +0x69 */
    unsigned char absence_cause;        /* +0x6a 0 "Illness", otherwise "Injured"; 100 "Perm." (FUN_0041ac80) */
    char absence_races;                 /* +0x6b races the driver still misses */
    char unknown_6c[2];                 /* +0x6c */
    unsigned char retired;              /* +0x6e */
    char unknown_6f[63];                /* +0x6f */
};

extern struct driver drivers[78];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int driver_padding_0, driver_padding_1, driver_padding_2, driver_padding_3, driver_padding_4,
    driver_padding_5, driver_padding_6, driver_padding_7, driver_padding_8, driver_padding_9,
    driver_padding_10, driver_padding_11, driver_padding_12, driver_padding_13, driver_padding_14;

#endif
