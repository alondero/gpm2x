/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042a450.

extern int panel_x;
extern int panel_width;
extern int panel_control_count;
int draw_formula_one_driver(int control, int redraw);
int draw_formula_one_driver_details(int redraw);
int draw_box(int x, int y, int width, int height, int style);

void draw_formula_one_drivers_panel(void)
{
    int i;

    draw_box(panel_x + 0x14, 0x41, panel_width - 0x28, 0xee, 1);
    for (i = 2; i < panel_control_count; i = i + 1) {
        draw_formula_one_driver(i, 0);
    }
    draw_formula_one_driver_details(0);
}
