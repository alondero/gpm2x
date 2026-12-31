/* The window in which the player changes gpm2x.ini. */
#ifndef GPM2X_OPTIONS_PAGE_H
#define GPM2X_OPTIONS_PAGE_H

#include <windows.h>

#include "options.h"

extern void (*options_window)(void); /* the new interface has its own; NULL without it */

void show_options_page(int owner);
void apply_option(enum option which); /* what has to happen now that an option has changed */

/* settings_page.c: the page in the look of the game. Returns 0 when it is off or cannot be shown. */
int show_settings_page(HWND owner);
int settings_next_value(enum option which, int step);

#endif
