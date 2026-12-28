/* The livery editor: the panel that "Select Car Colours" opens with the option livery_editor (src/port/livery_editor.c). */
#ifndef GPM2X_LIVERY_EDITOR_H
#define GPM2X_LIVERY_EDITOR_H

/* Opens the editor. 1 when it is on the screen; 0 when the pictures of the game cannot be read, and the panel of 1996
 * is to be shown instead. */
int livery_editor_open(void);

#endif