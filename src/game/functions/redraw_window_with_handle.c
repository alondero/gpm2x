/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5dc0.

int window_with_handle(int handle);
int redraw_current_window(void);
int push_window(int window);
int pop_window(void);

void redraw_window_with_handle(unsigned int handle)
{
    int window;
    int refresh_8;

    window = window_with_handle(handle);
    refresh_8 = 1;
    if (window != -1) {
        if (push_window(window) == -1) {
            refresh_8 = 0;
        }
        redraw_current_window();
        if (refresh_8 != 0) {
            pop_window();
        }
        return;
    }
}
