/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern signed char target_weather;
extern signed char weather_now;

int compound_for_weather()
{
    if (target_weather >= 2 || weather_now >= 2) {
        return 6;
    } else {
        return 9;
    }
}
