/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00446620.

int draw_page_background(char background);
int draw_panel_title(int as_heading);
int draw_select_team_row(unsigned int team, int redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_select_team_panel(void)
{
    int i;

    i = 0;
    draw_page_background(99);
    draw_panel_title(0);
    frame_controls(2, 0xe, 1);
    for (; i < 0xd; i = i + 1) {
        draw_select_team_row(i, 0);
    }
}
