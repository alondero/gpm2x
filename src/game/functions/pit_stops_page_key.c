/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern int pressed_key;
extern int active_control;
int control_is_disabled();
void pit_stops_page_action();

void pit_stops_page_key()
{
    if (pressed_key == 0x20 && control_is_disabled(2) == 0) {
        active_control = 2;
        pit_stops_page_action();
        pressed_key = 0;
    }
}
