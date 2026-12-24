/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407470.

extern int panel_y[];
extern int panel_height;
extern int panel_x[];
extern int panel_width;
void refresh_area();

void refresh_panel()
{
    refresh_area(panel_x[0], panel_y[0], panel_x[0] + panel_width, panel_y[0] + panel_height);
}
