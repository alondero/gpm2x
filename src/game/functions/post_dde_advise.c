/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535470.

extern int dde_timer_proc;
extern int dde_timer_id;
int dde_timer_step();
int __stdcall DdePostAdvise(int, int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void post_dde_advise(int instance, int topic, int item)
{
    DdePostAdvise(instance, topic, item);
    return;
    dde_timer_proc = (int)dde_timer_step;
    dde_timer_id = SetTimer(0, 1, 0x7d0, dde_timer_proc);
}
