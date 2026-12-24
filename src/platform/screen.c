/* Answers for a game that wants a screen with 256 colours. Screens of today have no colour table, so the game draws
 * into bitmaps with a table of their own (wing.c). It still asks Windows for the 20 colours at both ends of the table
 * that Windows kept for itself, because it draws boxes and texts with them.
 */
#include <windows.h>

#define FIXED_COLOURS 20

static const PALETTEENTRY first_colours[FIXED_COLOURS / 2] = {
    {0x00, 0x00, 0x00}, {0x80, 0x00, 0x00}, {0x00, 0x80, 0x00}, {0x80, 0x80, 0x00}, {0x00, 0x00, 0x80},
    {0x80, 0x00, 0x80}, {0x00, 0x80, 0x80}, {0xC0, 0xC0, 0xC0}, {0xC0, 0xDC, 0xC0}, {0xA6, 0xCA, 0xF0}};
static const PALETTEENTRY last_colours[FIXED_COLOURS / 2] = {
    {0xFF, 0xFB, 0xF0}, {0xA0, 0xA0, 0xA4}, {0x80, 0x80, 0x80}, {0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00},
    {0xFF, 0xFF, 0x00}, {0x00, 0x00, 0xFF}, {0xFF, 0x00, 0xFF}, {0x00, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF}};

int WINAPI screen_GetDeviceCaps(HDC dc, int question)
{
    switch (question) {
    case RASTERCAPS:
        return GetDeviceCaps(dc, question) | RC_PALETTE;
    case NUMCOLORS: /* on such a screen, those that never change */
    case NUMRESERVED:
        return FIXED_COLOURS;
    case SIZEPALETTE:
        return 256;
    }
    return GetDeviceCaps(dc, question);
}

UINT WINAPI screen_GetSystemPaletteUse(HDC dc)
{
    (void)dc;
    return SYSPAL_STATIC;
}

UINT WINAPI screen_GetSystemPaletteEntries(HDC dc, UINT start, UINT count, PALETTEENTRY *entries)
{
    UINT i, number;

    (void)dc;
    for (i = 0; i < count && start + i < 256; i++) {
        number = start + i;
        if (number < FIXED_COLOURS / 2) {
            entries[i] = first_colours[number];
        } else if (number >= 256 - FIXED_COLOURS / 2) {
            entries[i] = last_colours[number - (256 - FIXED_COLOURS / 2)];
        } else {
            ZeroMemory(&entries[i], sizeof(entries[i]));
        }
    }
    return i;
}
