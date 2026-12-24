/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ed4e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

typedef unsigned int UINT_PTR;

extern unsigned short movie_frame_time;
extern unsigned char text_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int stop_movie(int run_callback);

int start_movie_timer(void)
{

    UINT_PTR UVar1;

    UVar1 = SetTimer(main_window, 0x1f, (unsigned int)movie_frame_time, (TIMERPROC)0x0);
    if (UVar1 == 0) {
        show_message(main_window, load_text(0x2301), "FLI Play", 0);
        stop_movie(1);
        return 0;
    }
    else {
        return 1;
    }
}
