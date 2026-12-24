/* Replaces src/game/functions/set_system_colours.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma intrinsic(memset)

HPALETTE set_system_colours(unsigned char *colours, int count_2)
{
    int this_half;
    int index_6;
    struct {
        unsigned short version;
        unsigned short count;
        unsigned char colours[1024];
    } new_palette;
    HDC the_dc;
    int remaining_a;

    new_palette.version = 0x300;
    new_palette.count = 0x100;
    memset(new_palette.colours, 0, 0x400);
    the_dc = GetDC((HWND)0);
    if (GetSystemPaletteUse(the_dc) == 2) {
        for (index_6 = 0; index_6 < count_2; index_6 = index_6 + 1) {
            new_palette.colours[index_6 * 4] = colours[index_6 * 4 + 2];
            new_palette.colours[index_6 * 4 + 1] = colours[index_6 * 4 + 1];
            new_palette.colours[index_6 * 4 + 2] = colours[index_6 * 4];
            new_palette.colours[index_6 * 4 + 3] = 1;
        }
        for (; index_6 < 0x100; index_6 = index_6 + 1) {
            new_palette.colours[index_6 * 4 + 3] = 1;
        }
        new_palette.colours[0x3fc] = 0xff;
        new_palette.colours[0x3fd] = 0xff;
        new_palette.colours[0x3fe] = 0xff;
        new_palette.colours[0x3ff] = 0;
        new_palette.colours[0] = 0;
        new_palette.colours[1] = 0;
        new_palette.colours[2] = 0;
        new_palette.colours[3] = 0;
    }
    else {
        this_half = GetDeviceCaps(the_dc, 0x18);
        GetSystemPaletteEntries(the_dc, 0, 0x100, new_palette.colours);
        this_half = this_half / 2;
        for (index_6 = 0; index_6 < this_half; index_6 = index_6 + 1) {
            new_palette.colours[index_6 * 4 + 3] = 0;
        }
        remaining_a = count_2 - this_half;
        goto copy2_test;
    copy2_inc:
        index_6 = index_6 + 1;
    copy2_test:
        if (index_6 < remaining_a) {
            new_palette.colours[index_6 * 4] = colours[index_6 * 4 + 2];
            new_palette.colours[index_6 * 4 + 1] = colours[index_6 * 4 + 1];
            new_palette.colours[index_6 * 4 + 2] = colours[index_6 * 4];
            new_palette.colours[index_6 * 4 + 3] = 1;
            goto copy2_inc;
        }
    copy2_done:
        ;
        for (; index_6 < 0x100 - this_half; index_6 = index_6 + 1) {
            new_palette.colours[index_6 * 4 + 3] = 1;
        }
        for (index_6 = 0x100 - this_half; index_6 < 0x100; index_6 = index_6 + 1) {
            new_palette.colours[index_6 * 4 + 3] = 0;
        }
    }
    ReleaseDC((HWND)0, the_dc);
    return CreatePalette((LOGPALETTE *)&new_palette);
}
