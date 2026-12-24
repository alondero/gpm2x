/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004488d0.

extern int main_window;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_time_limit()
{
    KillTimer(main_window, 6);
}
