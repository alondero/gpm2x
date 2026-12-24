/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00410830.

extern int active_control;
extern short page_context;
void next_event();
void ask_to_play_on();

void best_team_vote_page_action()
{
    if (active_control != 0) {
        if (page_context == 10) {
            next_event();
        } else {
            ask_to_play_on();
        }
    }
}
