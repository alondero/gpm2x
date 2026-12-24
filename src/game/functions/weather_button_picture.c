/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern signed char target_weather;

int weather_button_picture()
{
    return target_weather * 2 + 0x33;
}
