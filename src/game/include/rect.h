/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The rectangle that Windows fills in: GetWindowRect, GetClientRect and DrawTextA write all four members. */
#ifndef RECT_H
#define RECT_H

struct rect {
    int left;                           /* +0x00 */
    int top;                            /* +0x04 */
    int right;                          /* +0x08 */
    int bottom;                         /* +0x0c */
};

#endif
