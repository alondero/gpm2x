/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00427c40.

extern char text_colour;
extern int panel_y[];
extern int panel_x;
void draw_panel_letters();

void draw_coloured_panel_text(int text, int x, int y, char colour)
{
    int old_colour;

    old_colour = text_colour;
    text_colour = colour;
    draw_panel_letters(text, x + panel_x, panel_y[0] + y);
    text_colour = old_colour;
}
