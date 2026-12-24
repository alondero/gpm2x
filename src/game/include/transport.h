/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* What each team takes to a race.
 *
 * team_transport holds 14 records of 0x62 bytes at virtual address 0x006515b0, worked out for each race by
 * show_transport_page (0x004a5360). transport_plans holds 13 records of 0x0e bytes at 0x006514e0: the
 * choices carried over from the race before.
 *
 * In taken, available and wanted: 0 designers, 1 engineers, 2 mechanics, 3 drivers, 4 cars and
 * 5 spare parts (percent).
 */
#ifndef TRANSPORT_H
#define TRANSPORT_H

struct transport {
    short taken[6];                     /* +0x00 */
    short available[6];                 /* +0x0c */
    int person_cost;                    /* +0x18 for each of the first four */
    int car_cost;                       /* +0x1c */
    int parts_cost;                     /* +0x20 for each percent */
    short flags;                        /* +0x24 1 not at this race */
    short staff[3][6];                  /* +0x26 staff taken: department, then the chief and five grades, best last */
    char cars_sent_out;                 /* +0x4a counted on the grid and as cars leave the pits */
    char unknown_4b[19];                /* +0x4b */
    unsigned char unread_5e;            /* +0x5e five times its place in a list from FUN_00511670; nothing reads it */
    unsigned char sponsors;             /* +0x5f number of sponsors */
    unsigned char hospitality;          /* +0x60 quality; its cost is for each sponsor (FUN_004a76f0) */
    unsigned char home_sponsor;         /* +0x61 1 when a sponsor is from this country; counts as two more */
};

struct transport_plan {
    short wanted[6];                    /* +0x00 */
    short hospitality;                  /* +0x0c */
};

extern struct transport team_transport[14];
extern struct transport_plan transport_plans[13];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int transport_padding_0, transport_padding_1, transport_padding_2, transport_padding_3, transport_padding_4,
    transport_padding_5, transport_padding_6, transport_padding_7, transport_padding_8, transport_padding_9,
    transport_padding_10, transport_padding_11, transport_padding_12;

#endif
