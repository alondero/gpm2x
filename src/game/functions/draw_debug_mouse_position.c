/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f93c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef sprintf
#undef strlen

extern unsigned char debug_kinds;
extern unsigned int debug_window;
extern unsigned int debug_mouse_x;
extern unsigned int debug_mouse_y;
int sprintf();
int strlen();

void draw_debug_mouse_position(HDC dc)
{
    char text_9[200];
    RECT debug_rect;
    RECT this_client;
    TEXTMETRICA the_metrics;

    if ((debug_kinds & 0x20) == 0x20) {
        GetClientRect(debug_window, &this_client);
        GetWindowRect(debug_window, &debug_rect);
        GetTextMetricsA(dc, &the_metrics);
        sprintf(text_9, "X,Y = %d,%d", debug_mouse_x - debug_rect.left, debug_mouse_y - debug_rect.top);
        SetBkColor(dc, 0xaaaaaa);
        this_client.top = this_client.bottom - (the_metrics.tmHeight + 1);
        ExtTextOutA(dc, 2, this_client.top, 2, &this_client, text_9, strlen(text_9), 0);
    }
}
