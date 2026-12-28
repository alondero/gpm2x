/* Labels of buttons whose hotkey is underlined. */
#ifndef GPM2X_LABELS_H
#define GPM2X_LABELS_H

/* The letter that starts underline_x pixels into the label in the game's own font, or -1 without an underline. */
int underlined_letter(const char *label, int underline_x, int underline_width);
/* draw_text, which with modern_fonts also underlines that letter where the new font has it. The answer is 1 if it did;
 * otherwise the caller draws the line of the original. */
int draw_label(const char *label, int x, int y, int font, int underline_x, int underline_width);

#endif
