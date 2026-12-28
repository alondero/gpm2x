/* Drawn icons in place of the pictures on buttons (src/platform/icons.h). */
#ifndef GPM2X_BUTTON_ICONS_H
#define GPM2X_BUTTON_ICONS_H

/* Puts the icon for this picture on the page and answers 1, or answers 0: then draw the picture. behind: the button lets
 * the page show through, so the page comes back from the saved screen first. lit: the button is the chosen one.
 */
int draw_button_icon(int pixels, int x, int y, int width, int height, int behind, int lit);

#endif
