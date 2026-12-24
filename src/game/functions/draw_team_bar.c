/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040d630.

extern short player_team;
extern unsigned char team_bar_shown;
int draw_next_race_bar(unsigned int team, unsigned char flags);
int restore_area(int x, int y, int width, int height);

void draw_team_bar(unsigned int redraw)
{
    if ((unsigned char)team_bar_shown != 0) {
        restore_area(500, 0, 0x8b, 0x14);
        if (redraw != 0) {
            draw_next_race_bar((int)player_team, 0);
        }
        else {
            draw_next_race_bar((int)player_team, 4);
        }
    }
}
