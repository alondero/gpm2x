/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f55b0.

extern unsigned char windows_are_shown;
extern unsigned int window_before_hiding;
int activate_window(int window);
int show_window(int window);

void show_windows(void)
{
    int i;

    i = 1;
    if (windows_are_shown != 0) {
        for (; i < 7; i = i + 1) {
            show_window(i);
        }
    }
    activate_window(window_before_hiding);
}
