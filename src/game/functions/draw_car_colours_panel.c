/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00447210.

extern unsigned int panel_title_height;
int draw_panel_title(int as_heading);
int draw_livery_prompt(int redraw);
int draw_livery_row(int team, int redraw);

void draw_car_colours_panel(void)
{
    int i;

    i = 0;
    panel_title_height = draw_panel_title(0);
    for (; i < 0xd; i = i + 1) {
        draw_livery_row(i, 0);
    }
    draw_livery_prompt(0);
}
