/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f94a0.

extern int main_window;
extern int debug_options_proc;
extern int debug_window;
int debug_options_dialog();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_debug_options_dialog()
{
    int instance;

    instance = GetWindowLongA(main_window, -6);
    debug_options_proc = (int)debug_options_dialog;
    DialogBoxParamA(instance, 0x6f, debug_window, debug_options_proc, 0);
}
