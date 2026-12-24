/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00450620.

extern int main_window;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_page_key_timers()
{
    KillTimer(main_window, 0xa);
    KillTimer(main_window, 0xb);
}
