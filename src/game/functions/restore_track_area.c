/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00494860.

int refresh_weather_button();
int restore_area();

void restore_track_area()
{
    restore_area(0, 0, 0x280, 0x190);
    refresh_weather_button(0);
}
