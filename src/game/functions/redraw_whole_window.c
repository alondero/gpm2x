/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5fd0.

extern int window_handle;
extern int current_window;
void paint_window();
__declspec(dllimport) int __stdcall GetClientRect(int, int *);

void redraw_whole_window()
{
    int rect[4];

    GetClientRect(window_handle, rect);
    paint_window(current_window, rect[0], rect[1], rect[2] - rect[0], rect[3] - rect[1], 0);
}
