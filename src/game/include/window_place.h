/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Where the windows beside the main one were last on the screen: 7 records at virtual address 0x0058ab30.
 *
 * remember_window_place (0x004f8ab0) stores a record when a window moves, and create_window (0x004f4bd0) opens the
 * next window of that kind in the same place.
 */
#ifndef WINDOW_PLACE_H
#define WINDOW_PLACE_H

struct place {
    int x;                              /* +0x00 -0x80000000 lets Windows choose */
    int y;                              /* +0x04 */
    int width;                          /* +0x08 */
    int height;                         /* +0x0c */
};

struct window_place {
    int kind;                           /* +0x00 as windows[].kind */
    struct place place;                 /* +0x04 */
};

extern struct window_place window_places[7];

#endif
