/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f7450.

int find_window();
void paint_window();

void paint_telemetry_window()
{
    paint_window(find_window(3), 0, 0, 0x13a, 0xe6, 0);
}
