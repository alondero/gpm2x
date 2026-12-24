/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ed4c0.

extern int main_window;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_movie_timer()
{
    KillTimer(main_window, 0x1f);
}
