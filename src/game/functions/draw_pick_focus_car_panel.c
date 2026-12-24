/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00526b00.

extern short focus_choice_count;
extern int panel_y;
extern int panel_x;
extern int panel_width;
void draw_box();
void draw_focus_car_row();

void draw_pick_focus_car_panel()
{
    int i;

    draw_box(panel_x + 0x12, panel_y + 0x22, panel_width - 0x24, 0xeb, 1);
    for (i = 0; i < focus_choice_count; i++) {
        draw_focus_car_row(i, 0);
    }
}
