/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00518580.

extern int race_buttons_held;
extern int race_buttons_need_draw;

void hold_race_buttons()
{
    race_buttons_held = 1;
    race_buttons_need_draw = 0;
}
