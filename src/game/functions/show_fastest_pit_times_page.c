/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00530060.

int lower_windows_count();
int palette_is_black();
int no_key_action();
void fade_to_black();
int draw_fastest_pit_times_page();
int fastest_pit_times_page_action();
void open_page();
void add_control();
void show_page();

void show_fastest_pit_times_page()
{
    lower_windows_count();
    if (palette_is_black() != 0) {
        fade_to_black(no_key_action);
    }
    open_page(draw_fastest_pit_times_page, fastest_pit_times_page_action, no_key_action);
    add_control(2, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
}
