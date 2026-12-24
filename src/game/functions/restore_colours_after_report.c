/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040fa50.

extern int memory_dc;
extern int window_dc;
void recolour_screen();
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void restore_colours_after_report(int show_screen)
{
    recolour_screen("remapfli.dat", 0);
    if (show_screen != 0) {
        WinGBitBlt(window_dc, 0, 0, 0x280, 0x1cc, memory_dc, 0, 0);
    }
}
