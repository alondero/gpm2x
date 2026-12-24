/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Sponsors: 26 companies of 0x1a bytes each at virtual address 0x006b2e30.
 *
 * A save file holds all 0x2a4 bytes. sign_sponsor (0x0047b0f0) gives a company to a team, and
 * draw_sponsors_time_page (0x0047ec10) shows company, wealth and country.
 */
#ifndef SPONSOR_H
#define SPONSOR_H

struct sponsor {
    short id;                           /* +0x00 index in the table of names at 0x0071e380 */
    short country;                      /* +0x02 index in country_names */
    short team;                         /* +0x04 last team it signed with; 14 is none */
    int money_signed;                   /* +0x06 total of its deals this season */
    short unread_0a;                    /* +0x0a 2 to 14, higher for a poorer company; nothing reads it */
    short unread_0c;                    /* +0x0c 1 to 14, lower for a poorer company; nothing reads it */
    short unknown_0e;                   /* +0x0e no code uses it */
    short wealth;                       /* +0x10 0 is the richest, 4 the poorest; the page draws 5 - wealth symbols */
    int money_left;                     /* +0x12 budget less money_signed */
    int budget;                         /* +0x16 for the season, by wealth (FUN_00430f10) */
};

struct wealth_group {
    int first;                          /* +0x00 place in sponsor_order */
    int last;                           /* +0x04 */
};

extern struct sponsor sponsors[26];
extern struct wealth_group wealth_groups[5]; /* 0x005ca150, by sponsors[].wealth (FUN_004bbf50) */

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int sponsor_padding_0, sponsor_padding_1, sponsor_padding_2, sponsor_padding_3, sponsor_padding_4,
    sponsor_padding_5, sponsor_padding_6, sponsor_padding_7, sponsor_padding_8, sponsor_padding_9,
    sponsor_padding_10, sponsor_padding_11, sponsor_padding_12;

#endif
