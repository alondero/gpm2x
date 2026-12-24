/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004505d0.

extern int main_window;
extern char ui_mode;
extern int panel_handler;
extern int page_handler;
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void start_control_repeat()
{
    SetTimer(main_window, 0xa, 0x1f4, 0);
    if (ui_mode == 0xa) {
        (*(void (*)())panel_handler)();
    } else {
        (*(void (*)())page_handler)();
    }
}
