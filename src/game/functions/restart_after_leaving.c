/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004119b0.

void stop_link_timer();
int palette_is_black();
int no_key_action();
void fade_to_black();
void leave_network_game();
void show_career_options_page();

void __stdcall restart_after_leaving(int window, int message, int timer, int time)
{
    stop_link_timer();
    if (palette_is_black() != 0) {
        fade_to_black(no_key_action);
    }
    leave_network_game();
    show_career_options_page();
}
