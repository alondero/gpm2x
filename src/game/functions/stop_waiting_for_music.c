/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3430.

extern int main_window;
extern int wanted_music;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_waiting_for_music()
{
    KillTimer(main_window, 0x47);
    wanted_music = 0;
}
