/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00465570.

extern char text_colour;
int draw_centred_text();
int draw_menu_strip();

void draw_title_text(int text)
{
    draw_menu_strip();
    text_colour = 10;
    draw_centred_text(text, 0x140, 4, 7);
}
