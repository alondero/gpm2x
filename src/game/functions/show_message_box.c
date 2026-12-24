/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044d8a0.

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

int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags)
{
    int second_k;
    int old_window;
    int the_result;

    old_window = current_window;
    second_k = window_handle;
    stop_game_timer();
    store_window(current_window, window_handle);
    message_box_state = 1;
    MessageBeep(flags & 0xffff);
    the_result = MessageBoxA((HWND)0x0, text, title, (unsigned int)(unsigned short)flags | 0x2000);
    activate_window(0);
    end_message_box();
    message_box_state = 0;
    if (race_page_open == 1) {
        restart_timers();
    }
    return the_result;
}
