/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eebf0.

extern int title_credits_wait;
extern int title_picture_number;
int no_key_action();
int start_page_timer();
int open_page();
int add_hotspot_key();
int show_page();
int fade_to_black();
int show_title_page();
int find_credits_pages();
int next_title_picture();

void start_title_show()
{
    title_picture_number = 1;
    title_credits_wait = 3;
    find_credits_pages();
    fade_to_black(no_key_action);
    open_page(next_title_picture, show_title_page, show_title_page);
    add_hotspot_key(2, 0, 0, 0x280, 0x1cc, 0x20);
    show_page(0);
    start_page_timer(next_title_picture, 1);
}
