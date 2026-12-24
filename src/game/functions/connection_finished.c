/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00503290.

void close_timed_notice();
void show_link_team_selection_panel();
void show_link_play_panel();

void connection_finished(int is_connected)
{
    close_timed_notice();
    if (is_connected != 0) {
        show_link_team_selection_panel();
    } else {
        show_link_play_panel();
    }
}
