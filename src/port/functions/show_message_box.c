/* Replaces src/game/functions/show_message_box.c.
 *
 * Changed: with the option modern_messages a message without a choice is a notice, and a question comes without the sound
 * of Windows. compat.h sends MessageBoxA to src/platform/messages.c, which draws the question.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char race_page_open;
extern unsigned int window_handle;
extern unsigned int message_box_state;
extern unsigned int current_window;
int stop_game_timer(void);
int restart_timers(void);
int activate_window(int window);
int store_window(int window, unsigned int handle);
int end_message_box(void);
int message_notice(const char *text, const char *title);
int message_is_drawn(HWND owner, UINT flags);

int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags)
{
    int the_result;

    if ((flags & MB_TYPEMASK) == MB_OK && message_notice(text, title)) {
        return IDOK;
    }
    stop_game_timer();
    store_window(current_window, window_handle);
    message_box_state = 1;
    if (!message_is_drawn(NULL, flags)) {
        MessageBeep(flags & 0xffff);
    }
    the_result = MessageBoxA((HWND)0x0, text, title, (unsigned int)(unsigned short)flags | 0x2000);
    activate_window(0);
    end_message_box();
    message_box_state = 0;
    if (race_page_open == 1) {
        restart_timers();
    }
    return the_result;
}
