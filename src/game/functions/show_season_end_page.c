/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ec1c0.

int no_key_action();
int open_page();
int add_control();
int show_page();
int play_position_tune();
int draw_season_end_page();
int season_end_page_action();

void show_season_end_page()
{
    play_position_tune(0);
    open_page(draw_season_end_page, season_end_page_action, no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
