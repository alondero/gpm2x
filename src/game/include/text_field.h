/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The text field that the player is typing in: one structure at virtual address 0x0068039c.
 *
 * open_text_field (0x0046f8b0) and its kin fill it, text_field_key (0x0046f960) edits the text, and FUN_00470270 copies
 * the finished text to target. The text itself, text_field_text at 0x006803d0, is a variable of its own: the code
 * takes its address in one instruction, and the address of an array inside a structure takes an addition as well. In comparisons its members load as members do and not as separate variables
 * (docs/MATCHING.md, "Where the operand order comes from").
 */
#ifndef TEXT_FIELD_H
#define TEXT_FIELD_H

struct text_field {
    unsigned int cursor;                /* +0x00 letters before the cursor */
    int left;                           /* +0x04 */
    int top;                            /* +0x08 */
    int right;                          /* +0x0c */
    int bottom;                         /* +0x10 */
    int text_x;                         /* +0x14 where the text is drawn */
    int text_y;                         /* +0x18 */
    char *target;                       /* +0x1c where the finished text is copied */
    unsigned int length;                /* +0x20 most letters the field takes */
    int control;                        /* +0x24 becomes active_control when the field is finished */
    int flags;                          /* +0x28 4 editing, 8 capitals, 0x10 on a page or panel */
    unsigned char overtype;             /* +0x2c 1 when the Insert key has turned on typing over letters */
    unsigned char is_fresh;             /* +0x2d 1 until the first key; a letter then replaces the whole text */
};

extern struct text_field text_field;

#endif
