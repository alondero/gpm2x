/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a3e10.

int stop_go_to_race_timer();
int close_notice();

void __stdcall go_to_race_timer(int a, int b, int c, int d)
{
    close_notice();
    stop_go_to_race_timer();
}
