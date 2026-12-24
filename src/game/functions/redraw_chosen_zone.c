/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047a030.

extern short player_team;
extern int page_choice_3;
void draw_car_sponsor();

void redraw_chosen_zone()
{
    draw_car_sponsor(player_team, 0, page_choice_3, -1, 1);
}
