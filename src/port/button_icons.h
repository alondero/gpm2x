/* Drawn icons in place of the pictures on buttons (src/platform/icons.h). */
#ifndef GPM2X_BUTTON_ICONS_H
#define GPM2X_BUTTON_ICONS_H

/* Puts the icon for this picture on the page and answers 1, or answers 0: then draw the picture. behind: the button lets
 * the page show through, so the page comes back from the saved screen first. lit: the button is the chosen one.
 */
int draw_button_icon(int pixels, int x, int y, int width, int height, int behind, int lit);

/* Whether the text is a rating, a row of stars (letters 0x80 to 0x83). */
int is_rating(const unsigned char *text);

/* With OPTION_VECTOR_UI: if the text is a rating, puts the stars on the page and answers 1.
 * The pixels of the font would lie under the drawn panels, and no font of Windows has these letters.
 */
int draw_rating(const unsigned char *text, int x, int y);

#endif
