/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ef0e0.

int no_key_action();
int call_after();
int load_backdrop();
int show_area();
int fade_to_black();
int leave_title_page();
int draw_copyright_text();

void draw_title_page()
{
    fade_to_black(no_key_action);
    load_backdrop("gpmtitle.pcx", 4);
    draw_copyright_text();
    show_area(0, 0, 0x280, 0x1cc);
    call_after(leave_title_page, 0x1b58);
}
