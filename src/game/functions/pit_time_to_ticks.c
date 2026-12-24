/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
int pit_time_to_ticks(int value)
{
    return value / 300 + 0x96;
}
