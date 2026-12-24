/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fcdd0.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGSetDIBColorTable

extern char cycling_colours;
extern unsigned int framebuffer;
extern int window_dc;
extern int memory_dc;
extern int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int set_system_colours(int colours, int count);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

void cycle_palette(void)
{
    int saved_2;
    int first_3;
    int *this_entry;
    unsigned int the_counter;

    saved_2 = framebuffer;
    this_entry = (int *)&cycling_colours;
    this_entry = (int *)&cycling_colours + 10;
    first_3 = *this_entry;
    for (the_counter = 10; the_counter < 0xfe; the_counter = the_counter + 1) {
        *this_entry = this_entry[1];
        this_entry = this_entry + 1;
    }
    this_entry[-1] = first_3;
    palette = set_system_colours(&cycling_colours, 0x100);
    use_palette(window_dc, palette, 0);
    WinGSetDIBColorTable(memory_dc, 0, 0x100, &cycling_colours);
}
