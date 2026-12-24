/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Small tables behind pop-ups: cars that went out, menu lines, and the tag game played while waiting.
 */
#ifndef POPUP_H
#define POPUP_H

struct car_out {
    int car;                            /* +0x00 */
    int kind;                           /* +0x04 0x1c opens the pit board panel */
    int value;                          /* +0x08 depends on kind */
};

struct menu_line {
    int left;                           /* +0x00 */
    int top;                            /* +0x04 */
    int right;                          /* +0x08 */
    int bottom;                         /* +0x0c */
    int submenu_value;                  /* +0x10 menu_line_at_mouse returns it for a line of the open submenu */
};

struct tag_player {
    int x;                              /* +0x00 */
    int y;                              /* +0x04 */
    int ticks;                          /* +0x08 counts down from 100 for the player who is it */
};

extern struct car_out cars_out[26];
extern struct menu_line menu_lines[15];
extern struct tag_player tag_players[4];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int popup_padding_0, popup_padding_1, popup_padding_2, popup_padding_3, popup_padding_4,
    popup_padding_5, popup_padding_6, popup_padding_7, popup_padding_8, popup_padding_9,
    popup_padding_10, popup_padding_11;

#endif
