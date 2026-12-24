/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00406da0.

extern char panel_text[];
int strcpy();
void draw_panel_control();

void set_panel_text(int control, int text)
{
    strcpy(&panel_text[control * 50], text);
    draw_panel_control(control, 0);
}
