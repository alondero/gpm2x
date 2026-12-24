/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047e7d0.

int draw_page_background();
int load_sponsor_buttons();
int show_sponsors_time_page();

void open_sponsors_time_page()
{
    load_sponsor_buttons();
    draw_page_background(0xd);
    show_sponsors_time_page();
}
