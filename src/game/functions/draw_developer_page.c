/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d2660.

extern int page_choice_1;
int draw_page_background();
int draw_developer_screen();

void draw_developer_page()
{
    draw_page_background(0x1d);
    draw_developer_screen(page_choice_1);
}
