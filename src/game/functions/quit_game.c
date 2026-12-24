/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00402a10.

#include <windows.h>

extern char help_file_name[];
extern int window_dc;
extern int main_window;
extern int palette;
int cancel_delayed_call();
int stop_page_timer();
int play_silence();
int stop_movie();
int tell_players_leaving();

void quit_game(void)
{
    tell_players_leaving();
    stop_movie(0);
    play_silence();
    stop_page_timer();
    cancel_delayed_call();
    WinHelpA((HWND)main_window, help_file_name, 2, 0);
    if (palette != 0) {
        DeleteObject(SelectPalette((HDC)window_dc, (HPALETTE)GetStockObject(0xf), 0));
    }
    palette = 0;
    ReleaseDC((HWND)main_window, (HDC)window_dc);
    PostQuitMessage(0);
}
