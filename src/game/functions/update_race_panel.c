/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern short two_cars_view_on;
void draw_two_cars_panel(int mask, int now);
void draw_race_panel(int mask, int now);

void update_race_panel(int mask, int now)
{
    if (two_cars_view_on != 0) {
        draw_two_cars_panel(mask, now);
    } else {
        draw_race_panel(mask, now);
    }
}
