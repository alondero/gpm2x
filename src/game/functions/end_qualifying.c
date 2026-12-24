/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8f00.

extern short qualifying_is_over;
int finish_qualifying();
int activate_window();

void end_qualifying()
{
    activate_window(0);
    finish_qualifying();
    qualifying_is_over = 1;
}
