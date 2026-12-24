/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050bf00.

int hide_and_fade();
int show_after_session();

void end_race_session()
{
    hide_and_fade(show_after_session, 0);
}
