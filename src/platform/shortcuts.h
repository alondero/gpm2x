/* Keys that the original did not have (src/port/shortcuts.c). */
#ifndef GPM2X_SHORTCUTS_H
#define GPM2X_SHORTCUTS_H

/* A key message on its way to the game; only WM_KEYDOWN, WM_SYSKEYDOWN and WM_SYSCHAR can be shortcuts. Returns 1 when the key was a shortcut, and the game does not see it then. */
int shortcut_pressed(unsigned int message, int key, int is_repeated);

/* The lines that the help window shows. */
extern const char shortcut_help[];

#endif
