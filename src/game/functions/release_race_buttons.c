/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005185a0.

extern int race_buttons_held;
extern int race_buttons_need_draw;
int draw_race_buttons();

void release_race_buttons()
{
    if (race_buttons_need_draw != 0) {
        draw_race_buttons(0, 1);
    }
    race_buttons_held = 0;
    race_buttons_need_draw = 0;
}
