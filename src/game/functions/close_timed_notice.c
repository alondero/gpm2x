/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508290.

extern int connecting_timer_id;
int close_notice();
__declspec(dllimport) int __stdcall KillTimer(int, int);

void close_timed_notice()
{
    KillTimer(0, connecting_timer_id);
    close_notice();
}
