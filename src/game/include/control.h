/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Buttons, lists and other controls on the screen (docs/CONTROL-SYSTEM.md).
 *
 * page_controls belong to a full screen and panel_controls to the panel in front of it.
 * Both tables are followed by the next variable after exactly 190 records. A member called
 * field_XX is one whose meaning is not proven yet.
 */
#ifndef CONTROL_H
#define CONTROL_H

struct control {
    int type;                           /* +0x00 docs/CONTROL-SYSTEM.md lists them */
    int left;                           /* +0x04 */
    int top;                            /* +0x08 */
    int right;                          /* +0x0c */
    int bottom;                         /* +0x10 */
    int is_picture_button;              /* +0x14 1 when a picture of its own replaces the tiles */
    int key;                            /* +0x18 keyboard shortcut */
    int text_x;                         /* +0x1c */
    int pressed_picture;                /* +0x20 picture while the mouse button is down (FUN_0044eb90) */
    int picture;                        /* +0x24 picture at other times */
    int tiles;                          /* +0x28 width in tiles, less the two ends */
    int value;                          /* +0x2c what the control stands for; the handler reads it */
    int underline_width;                /* +0x30 line below the letter of the shortcut; 0 is none */
    int underline_x;                    /* +0x34 from the start of the text */
    int refresh_right;                  /* +0x38 right edge of the area that is redrawn */
    unsigned int flags;                 /* +0x3c bits; docs/CONTROL-SYSTEM.md */
};

extern struct control page_controls[190];
extern struct control panel_controls[190];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int control_padding_0, control_padding_1, control_padding_2, control_padding_3, control_padding_4,
    control_padding_5, control_padding_6, control_padding_7, control_padding_8, control_padding_9,
    control_padding_10, control_padding_11, control_padding_12, control_padding_13;

/* The value of the control that was just used, on a panel or on the page behind it. The compiler keeps the
 * value of a conditional expression in a stack slot of its own. */
#define chosen_value() (ui_mode == 10 ? panel_controls[panel_control].value : page_controls[active_control].value)

/* Why the same panel or page was called, and its bits: event 1 is the mouse coming onto the control, 3 leaving it,
 * 4 a release and 5 a press; bit 1 is a busy handler and bit 4 a button that is held (docs/CONTROL-SYSTEM.md). */
#define event_is(number) (ui_mode == 10 ? panel_event == number : page_event == number)
#define flag_is_set(bit) (ui_mode == 10 ? panel_flags & bit : page_flags & bit)

#endif
