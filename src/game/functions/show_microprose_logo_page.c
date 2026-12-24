/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eea70.

int no_key_action();
int run_delayed_call();
int open_page();
int add_hotspot_key();
int show_page();
int fade_to_black();
int draw_microprose_logo_page();

void show_microprose_logo_page()
{
    fade_to_black(no_key_action);
    open_page(draw_microprose_logo_page, run_delayed_call, no_key_action);
    add_hotspot_key(2, 0, 0, 0x280, 0x1cc, 0x20);
    show_page(0);
    draw_microprose_logo_page();
}
