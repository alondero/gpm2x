/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Car parts: 16 for each of 19 components at virtual address 0x006b2250 (docs/CAR-COMPONENTS.md).
 *
 * The game keeps them in one row: a part is parts[component * 16 + part].
 * FUN_0042bf70 works out the costs at the start of a career.
 */
#ifndef PART_H
#define PART_H

struct part {
    int cost;                           /* +0x00 -1 when the part does not exist */
    short score;                        /* +0x04 what the part adds to the car; -1 when it does not exist */
};

extern struct part parts[304];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int part_padding_0, part_padding_1, part_padding_2, part_padding_3, part_padding_4,
    part_padding_5, part_padding_6, part_padding_7, part_padding_8, part_padding_9,
    part_padding_10, part_padding_11, part_padding_12, part_padding_13, part_padding_14;

#endif
