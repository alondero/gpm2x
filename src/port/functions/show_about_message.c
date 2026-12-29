/* Replaces src/game/functions/show_about_message.c.
 *
 * Changed: with the option modern_messages this stays until the player closes it. As a notice it would go by itself.
 */
#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern int main_window;
extern int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int message_is_drawn(HWND owner, UINT flags);
int sprintf();

void show_about_message(void)
{
    char this_text[400];

    sprintf(this_text, "%s %s\n\n%s", load_text(0x1298), "1.02b", load_title(0x251c));
    if (message_is_drawn((HWND)main_window, MB_OK)) {
        MessageBoxA((HWND)main_window, this_text, load_title(0x1299), MB_OK);
        return;
    }
    show_message(main_window, this_text, load_title(0x1299), 0x30);
}
