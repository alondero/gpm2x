/* The messages of the game, drawn like the rest of it instead of as boxes of Windows (OPTION_MODERN_MESSAGES).
 *
 * What only informs is a notice: it slides in at the upper right, takes no key and no focus, and goes by itself. What
 * needs an answer is a card in the middle of the darkened page, and the game waits for it as it did for MessageBox.
 */
#ifndef GPM2X_MESSAGES_H
#define GPM2X_MESSAGES_H

#include <windows.h>

/* Returns 0 when the message has to be shown as in the original: with the option off, or without a window of the game. */
int message_notice(const char *text, const char *title);
/* 1 when message_MessageBoxA will draw this question itself. */
int message_is_drawn(HWND owner, UINT flags);

/* What the game's own calls of MessageBoxA become (compat.h). */
#ifndef MessageBoxA /* with compat.h, windows.h has declared it under this name */
int WINAPI message_MessageBoxA(HWND owner, LPCSTR text, LPCSTR title, UINT flags);
#endif

/* For tests. */
int message_reading_time(const char *text); /* how long a notice stays, in milliseconds */
int message_test_notices(int *waiting);     /* how many notices are on the screen, and how many wait for room */
void message_test_pass_time(int milliseconds); /* as if the player reads, whatever is in front */

#endif
