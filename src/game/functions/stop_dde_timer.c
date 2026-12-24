/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535420.

extern int dde_timer_proc;
extern int dde_timer_id;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_dde_timer()
{
    if (dde_timer_proc != 0) {
    }
    dde_timer_proc = 0;
    if (dde_timer_id != 0) {
        if (KillTimer(0, dde_timer_id) != 0) {
            dde_timer_id = 0;
        }
    }
}
