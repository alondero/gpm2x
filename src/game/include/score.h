/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The high score table: records.dat, 0x3c2 bytes at virtual address 0x005be7c0.
 *
 * The page shows fifteen rows. add_high_score (0x004e5330) fills the sixteenth, and insert_high_score (0x004e5540)
 * sorts all of them, so the lowest one drops out of sight.
 */
#ifndef SCORE_H
#define SCORE_H

struct high_score {
    short year;                         /* +0x00 */
    char team[20];                      /* +0x02 */
    char manager[20];                   /* +0x16 */
    short position;                     /* +0x2a 0 is the champion; 0xff in an empty row */
    short points;                       /* +0x2c */
    short wins;                         /* +0x2e */
    char date[10];                      /* +0x30 from _strdate */
    unsigned char is_new;               /* +0x3a insert_high_score counts the row and clears this */
};

struct high_score_table {
    struct high_score rows[16];         /* +0x000 */
    short count;                        /* +0x3c0 rows in use, at most 15 */
};

extern struct high_score_table high_scores;

#endif
