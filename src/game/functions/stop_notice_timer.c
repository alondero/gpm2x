/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a6f0.

extern int notice_timer_proc;
extern int notice_timer_id;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void stop_notice_timer()
{
    if (notice_timer_proc != 0) {
    }
    notice_timer_proc = 0;
    if (notice_timer_id != 0) {
        if (KillTimer(0, notice_timer_id) != 0) {
            notice_timer_id = 0;
        }
    }
}
