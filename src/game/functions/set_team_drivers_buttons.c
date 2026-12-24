/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00416e20.

extern short player_team;
extern int page_subject;
int shade_control(int control, int redraw);
int enable_control(int control, int redraw);

void set_team_drivers_buttons(void)
{
    if (player_team == page_subject) {
        enable_control(4, 0);
        enable_control(5, 0);
        enable_control(6, 0);
    }
    else {
        shade_control(4, 0);
        shade_control(5, 0);
        shade_control(6, 0);
    }
}
