/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ef140.

int no_key_action();
int cancel_delayed_call();
int show_career_options_page();
int fade_to_black();
int play_silence();

void leave_title_page()
{
    play_silence();
    fade_to_black(no_key_action);
    cancel_delayed_call();
    show_career_options_page();
}
