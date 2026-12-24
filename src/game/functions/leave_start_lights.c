/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050bca0.

int open_race_page();
int resume_race_clock();

void leave_start_lights()
{
    open_race_page();
    resume_race_clock();
}
