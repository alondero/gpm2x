/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Ten names and numbers at virtual address 0x006b2cd0. reset_game_data (0x0042cc20) fills them with "Part 0" to
 * "Part 9" and zeros, and the save file keeps all 0x154 bytes; nothing reads them.
 */
#ifndef NUMBERED_PART_H
#define NUMBERED_PART_H

struct numbered_part {
    char name[30];                      /* +0x00 */
    int value;                          /* +0x1e */
};

extern struct numbered_part numbered_parts[10];

#endif
