/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* One row of a table that qsort puts in order with compare_unsigned (0x00511610), which looks at the first four bytes.
 * Every such table in the game has rows of six bytes. A big score comes last, so callers store 9 - ability.
 */
#ifndef SORT_H
#define SORT_H

struct sort_entry {
    unsigned int score;                 /* +0x00 */
    unsigned char item;                 /* +0x04 what is sorted: a car, team, driver or person */
    unsigned char unused;               /* +0x05 */
};

#endif
