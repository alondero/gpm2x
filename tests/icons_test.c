/* Draws every icon of src/platform/icon_art.h. With the name of a file, it also makes a picture of them all (PPM). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "icons.h"

#define SIDE 96
#define COLUMNS 16

static const char *const names[] = {
#define ICON(name, shape) #name,
#include "icon_art.h"
#undef ICON
};
static int failures;

static void check(int good, const char *what, const char *icon)
{
    if (!good) {
        printf("FAILED: %s: %s\n", what, icon);
        failures++;
    }
}

static int covered(const unsigned *pixels, int width, int height)
{
    int i, count = 0;

    for (i = 0; i < width * height; i++) {
        count += pixels[i] >> 24 > 128;
    }
    return count;
}

int main(int argc, char **argv)
{
    static const int sizes[][2] = {{60, 44}, {52, 28}, {24, 22}, {16, 16}, {4, 4}, {150, 97}};
    static unsigned pixels[150 * 100], again[150 * 100];
    int rows = (ICON_COUNT + COLUMNS - 1) / COLUMNS, icon, i, x, y;
    unsigned char *sheet = calloc((size_t)rows * SIDE * COLUMNS * SIDE, 3);

    for (icon = 0; icon < ICON_COUNT; icon++) {
        for (i = 0; i < (int)(sizeof(sizes) / sizeof(sizes[0])); i++) {
            int width = sizes[i][0], height = sizes[i][1], clean = 1;
            check(icon_draw((enum icon)icon, width, height, pixels), "the shape can be read to its end", names[icon]);
            if (width >= 16) {
                check(covered(pixels, width, height) > width * height / 40, "something is to be seen", names[icon]);
            }
            for (x = 0; x < width * height; x++) { /* colours are multiplied by alpha, so none is above it */
                unsigned a = pixels[x] >> 24;
                clean = clean && (pixels[x] >> 16 & 255) <= a && (pixels[x] >> 8 & 255) <= a && (pixels[x] & 255) <= a;
            }
            check(clean, "no colour is brighter than its alpha", names[icon]);
        }
        icon_draw((enum icon)icon, 88, 88, pixels);
        icon_draw((enum icon)icon, 88, 88, again);
        check(memcmp(pixels, again, 88 * 88 * sizeof(*pixels)) == 0, "it looks the same each time", names[icon]);
        for (y = 0; sheet != NULL && y < 88; y++) {
            for (x = 0; x < 88; x++) {
                unsigned from = pixels[y * 88 + x], back = 255 - (from >> 24);
                unsigned char *to = sheet + 3 * ((icon / COLUMNS * SIDE + y + 4) * COLUMNS * SIDE + icon % COLUMNS * SIDE + x + 4);
                to[0] = (unsigned char)((from >> 16 & 255) + 58 * back / 255);
                to[1] = (unsigned char)((from >> 8 & 255) + 70 * back / 255);
                to[2] = (unsigned char)((from & 255) + 86 * back / 255);
            }
        }
    }
    check(!icon_draw(ICON_COUNT, 20, 20, pixels) && !icon_draw(ICON_TICK, 3, 20, pixels), "nothing for a wrong number or size", "-");
    if (argc > 1 && sheet != NULL) {
        FILE *file = fopen(argv[1], "wb");
        if (file != NULL) {
            fprintf(file, "P6\n%d %d\n255\n", COLUMNS * SIDE, rows * SIDE);
            fwrite(sheet, 3, (size_t)rows * SIDE * COLUMNS * SIDE, file);
            fclose(file);
        }
    }
    free(sheet);
    printf("%d icons, %d failures\n", ICON_COUNT, failures);
    return failures != 0;
}
