/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044dee0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int kept_system_colours[];
extern int system_colour_numbers[];
extern unsigned char game_system_colours;

void switch_system_colours(int on)
{
    int dc;
    unsigned int index;

    dc = GetDC(0);
    if ((on != 0) && (GetSystemPaletteUse(dc) == 1)) {
        for (index = 0; index < 0x13; index = index + 1) {
            kept_system_colours[index] = GetSysColor(system_colour_numbers[index]);
        }
        SetSystemPaletteUse(dc, 2);
        SetSysColors(0x13, &system_colour_numbers, &game_system_colours);
        goto end;
    }
    if ((on == 0) && (GetSystemPaletteUse(dc) == 2)) {
        SetSystemPaletteUse(dc, 1);
        SetSysColors(0x13, &system_colour_numbers, &kept_system_colours);
    }
end:
    ReleaseDC(0, dc);
}
