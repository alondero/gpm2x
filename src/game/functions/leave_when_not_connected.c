/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508000.

void close_notice();
void tell_players_leaving();
void show_career_options_page();

void leave_when_not_connected(int is_connected)
{
    if (is_connected == 0) {
        close_notice();
        tell_players_leaving();
        show_career_options_page();
    }
}
