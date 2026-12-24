/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* What Windows hands to a window procedure: CREATESTRUCT with message 1 (WM_CREATE) and MINMAXINFO with message
 * 0x24 (WM_GETMINMAXINFO). */
#ifndef WINDOW_MESSAGE_H
#define WINDOW_MESSAGE_H

struct window_creation {
    int parameter;                      /* +0x00 */
    int instance;                       /* +0x04 */
    int menu;                           /* +0x08 */
    int parent;                         /* +0x0c */
    int height;                         /* +0x10 */
    int width;                          /* +0x14 */
};

struct window_limits {
    int unread_00[6];                   /* +0x00 */
    int smallest_width;                 /* +0x18 */
    int smallest_height;                /* +0x1c */
    int largest_width;                  /* +0x20 */
    int largest_height;                 /* +0x24 */
};

#endif
