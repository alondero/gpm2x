/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f5540.

extern unsigned int main_window;
extern unsigned int window_handle;
extern unsigned int window_before_hiding;
extern unsigned int current_window;
int hide_window(int window);
int store_window(int window, unsigned int handle);

void hide_windows(void)
{
    int i;

    for (i = 1, window_before_hiding = current_window; i < 7; i = i + 1) {
        hide_window(i);
    }
    if (window_handle == main_window) {
        store_window(0, main_window);
    }
}
