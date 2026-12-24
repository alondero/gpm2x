/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044ddc0.

void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
__declspec(dllimport) int __stdcall CreatePalette(int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall RealizePalette(int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SelectPalette(int, int, int);

void clear_system_palette(void)
{
    struct {
        short version;
        short entry_count;
        struct {
            char red;
            char green;
            char blue;
            char flags;
        } entries[256];
    } palette;
    int i;
    int this_old_palette;
    int the_dc;

    palette.version = 0x300;
    palette.entry_count = 0x100;
    memset(palette.entries, 0, 0x400);
    this_old_palette = 0;
    for (i = 0; i < 0x100; i++) {
        palette.entries[i].red = 0;
        palette.entries[i].green = 0;
        palette.entries[i].blue = 0;
        palette.entries[i].flags = 4;
    }
    the_dc = GetDC(0);
    this_old_palette = CreatePalette((int)&palette.version);
    this_old_palette = SelectPalette(the_dc, this_old_palette, 0);
    RealizePalette(the_dc);
    this_old_palette = SelectPalette(the_dc, this_old_palette, 0);
    DeleteObject(this_old_palette);
    ReleaseDC(0, the_dc);
}
