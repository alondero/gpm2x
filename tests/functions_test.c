/* Functions of the game that can run on their own. Compiled like the game (CMakeLists.txt). */
#include <stdio.h>
#include <windows.h>

HPALETTE set_system_colours(unsigned char *colours, int count);

static int failures;

static void check(int passed, const char *what)
{
    printf("%s: %s\n", passed ? "ok" : "FAILED", what);
    failures += !passed;
}

static void check_set_system_colours(void)
{
    RGBQUAD colours[256];
    PALETTEENTRY result[256];
    HPALETTE palette;
    int i, wrong = 0;

    for (i = 0; i < 256; i++) {
        colours[i].rgbRed = (BYTE)i;
        colours[i].rgbGreen = (BYTE)(255 - i);
        colours[i].rgbBlue = (BYTE)(i ^ 0x55);
    }
    palette = set_system_colours((unsigned char *)colours, 256);
    check(GetPaletteEntries(palette, 0, 256, result) == 256, "a colour table has 256 colours");
    for (i = 10; i < 246; i++) {
        wrong += result[i].peRed != i || result[i].peGreen != 255 - i || result[i].peBlue != (i ^ 0x55);
    }
    check(wrong == 0, "colours 10 to 245 are those of the game");
    check(result[3].peRed == 0x80 && result[3].peGreen == 0x80 && result[3].peBlue == 0,
          "the first ten colours are those of Windows");
    DeleteObject(palette);
}

int main(void)
{
    check_set_system_colours();
    return failures != 0;
}
