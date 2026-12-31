/* See art.h. The old pictures have 256 colours and are small, so logos and flags are drawn no larger than they are, and
 * photographs lie behind a page or in a card. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../platform/image.h"
#include "../platform/mods.h"
#include "../platform/options.h"
#include "art.h"
#include "game.h"
#include "kit.h"

#define PICTURES 160
#define LOGOS 64
#define COUNTRIES 24

int helmet_number(int driver);

static int last_serial = 1000;

static struct picture_file {
    char name[60];
    int is_mood;
    struct image image; /* without pixels: the file is not there */
} pictures[PICTURES];
static int picture_count;

static unsigned char *read_file(const char *name, long *size)
{
    FILE *file = fopen(mod_file(name), "rb");
    unsigned char *bytes = NULL;

    if (file != NULL) {
        fseek(file, 0, SEEK_END);
        *size = ftell(file);
        fseek(file, 0, SEEK_SET);
        if (*size > 0 && (bytes = malloc(*size)) != NULL && fread(bytes, 1, *size, file) != (size_t)*size) {
            free(bytes);
            bytes = NULL;
        }
        fclose(file);
    }
    return bytes;
}

static unsigned int colour_of(const unsigned char *palette, int index)
{
    return 0xFF000000u | palette[index * 3] << 16 | palette[index * 3 + 1] << 8 | palette[index * 3 + 2];
}

static int decode_pcx(const unsigned char *bytes, long size, struct image *image)
{
    int width, height, line, x, y;
    long at = 128;
    const unsigned char *palette = bytes + size - 768;

    if (size < 128 + 769 || bytes[0] != 10 || bytes[3] != 8) {
        return 0;
    }
    width = (bytes[8] | bytes[9] << 8) - (bytes[4] | bytes[5] << 8) + 1;
    height = (bytes[10] | bytes[11] << 8) - (bytes[6] | bytes[7] << 8) + 1;
    line = bytes[66] | bytes[67] << 8;
    if (width <= 0 || height <= 0 || width > 4096 || height > 4096 || line < width
        || (image->pixels = calloc((size_t)width * height, 4)) == NULL) {
        return 0;
    }
    for (y = 0; y < height; y++) {
        for (x = 0; x < line && at < size - 768;) {
            int count = 1, value = bytes[at++];

            if (value >= 0xC0 && at < size - 768) {
                count = value & 0x3F;
                value = bytes[at++];
            }
            for (; count > 0 && x < line; count--, x++) {
                if (x < width) {
                    image->pixels[y * width + x] = colour_of(palette, value);
                }
            }
        }
    }
    image->width = width;
    image->height = height;
    return 1;
}

/* A photograph with 256 colours is a pattern of dots, which looks like sand when it is enlarged. A pixel becomes the
 * mean of those around it that are nearly like it, so that edges stay. */
static void remove_dots(struct image *image)
{
    unsigned int *from = malloc((size_t)image->width * image->height * 4);
    int x, y, dx, dy, round;

    for (round = 0; round < 2 && from != NULL; round++) {
        int limit = round == 0 ? 90 : 60;

        memcpy(from, image->pixels, (size_t)image->width * image->height * 4);
        for (y = 1; y < image->height - 1; y++) {
            for (x = 1; x < image->width - 1; x++) {
                unsigned int own = from[y * image->width + x];
                int red = own >> 16 & 255, green = own >> 8 & 255, blue = own & 255;
                int sum[3] = {red * 2, green * 2, blue * 2}, count = 2;

                for (dy = -1; dy <= 1; dy++) {
                    for (dx = -1; dx <= 1; dx++) {
                        unsigned int near_one = from[(y + dy) * image->width + x + dx];
                        int r = near_one >> 16 & 255, g = near_one >> 8 & 255, b = near_one & 255;

                        if (abs(r - red) + abs(g - green) + abs(b - blue) < limit) {
                            sum[0] += r;
                            sum[1] += g;
                            sum[2] += b;
                            count++;
                        }
                    }
                }
                image->pixels[y * image->width + x] = 0xFF000000u | sum[0] / count << 16 | sum[1] / count << 8 | sum[2] / count;
            }
        }
    }
    free(from);
}

static void load_picture(const char *name, struct image *image)
{
    char path[IMAGE_PATH_MAX];
    unsigned char *bytes;
    long size;

    if (option(OPTION_IMAGE_FILES) && image_find_page(name, path, sizeof(path)) == 1) {
        struct image_pixels found;

        if (image_load(path, 0, 0, NULL, &found)) {
            int i;

            if ((image->pixels = malloc((size_t)found.width * found.height * 4)) != NULL) {
                image->width = found.width;
                image->height = found.height;
                for (i = 0; i < found.width * found.height; i++) {
                    image->pixels[i] = colour_of(found.palette, found.pixels[i]);
                }
            }
            image_free(&found);
        }
        if (image->pixels != NULL) {
            return;
        }
    }
    if ((bytes = read_file(name, &size)) != NULL) {
        if (decode_pcx(bytes, size, image)) {
            remove_dots(image);
        }
        free(bytes);
    }
}

/* A small copy, smoothed several times over: enlarged again it is only light and colour. */
static void make_mood(const struct image *from, struct image *to)
{
    int x, y, i, round;
    unsigned int *spare;

    to->width = 40;
    to->height = 24;
    to->pixels = calloc(40 * 24, 4);
    spare = calloc(40 * 24, 4);
    if (to->pixels == NULL || spare == NULL) {
        free(spare);
        return;
    }
    for (y = 0; y < 24; y++) {
        for (x = 0; x < 40; x++) {
            unsigned int sum[3] = {0}, count = 0;
            int px, py;

            for (py = y * from->height / 24; py < (y + 1) * from->height / 24; py += 2) {
                for (px = x * from->width / 40; px < (x + 1) * from->width / 40; px += 2) {
                    unsigned int pixel = from->pixels[py * from->width + px];

                    sum[0] += pixel >> 16 & 255;
                    sum[1] += pixel >> 8 & 255;
                    sum[2] += pixel & 255;
                    count++;
                }
            }
            if (count > 0) {
                to->pixels[y * 40 + x] = 0xFF000000u | sum[0] / count << 16 | sum[1] / count << 8 | sum[2] / count;
            }
        }
    }
    for (round = 0; round < 5; round++) {
        for (i = 0; i < 40 * 24; i++) {
            unsigned int sum[3] = {0}, count = 0;
            int dx, dy;

            for (dy = -1; dy <= 1; dy++) {
                for (dx = -1; dx <= 1; dx++) {
                    int px = i % 40 + dx, py = i / 40 + dy;

                    if (px >= 0 && px < 40 && py >= 0 && py < 24) {
                        unsigned int pixel = to->pixels[py * 40 + px];

                        sum[0] += pixel >> 16 & 255;
                        sum[1] += pixel >> 8 & 255;
                        sum[2] += pixel & 255;
                        count++;
                    }
                }
            }
            spare[i] = 0xFF000000u | sum[0] / count << 16 | sum[1] / count << 8 | sum[2] / count;
        }
        memcpy(to->pixels, spare, 40 * 24 * 4);
    }
    free(spare);
}

static const struct image *find_picture(const char *name, int is_mood)
{
    struct picture_file *picture;
    int i;

    for (i = 0; i < picture_count; i++) {
        if (pictures[i].is_mood == is_mood && strcmp(pictures[i].name, name) == 0) {
            return pictures[i].image.pixels != NULL ? &pictures[i].image : NULL;
        }
    }
    if (picture_count == PICTURES) { /* long unused ones are as likely as any: start again */
        for (i = 0; i < PICTURES; i++) {
            free(pictures[i].image.pixels);
        }
        memset(pictures, 0, sizeof(pictures));
        picture_count = 0;
    }
    picture = &pictures[picture_count++];
    snprintf(picture->name, sizeof(picture->name), "%s", name);
    picture->is_mood = is_mood;
    picture->image.serial = ++last_serial;
    if (is_mood) {
        struct image whole = {0};

        load_picture(name, &whole);
        if (whole.pixels != NULL) {
            make_mood(&whole, &picture->image);
            free(whole.pixels);
        }
    } else {
        load_picture(name, &picture->image);
    }
    return picture->image.pixels != NULL ? &picture->image : NULL;
}

const struct image *art_picture(const char *name)
{
    return find_picture(name, 0);
}

const struct image *art_mood(const char *name)
{
    return find_picture(name, 1);
}

/* Small pictures without a palette of their own. All pages give their colours the same places. */
static const unsigned char *shared_palette(void)
{
    static unsigned char palette[768];
    static int is_known;
    unsigned char *bytes;
    long size;

    if (!is_known) {
        is_known = 1;
        if ((bytes = read_file("main1.pcx", &size)) != NULL) {
            if (size > 768) {
                memcpy(palette, bytes + size - 768, 768);
            }
            free(bytes);
        }
    }
    return palette;
}

static const struct image *load_block(struct image *image, const char *sheet, int number, int width, int height)
{
    unsigned char block[64 * 64], found[IMAGE_PATH_MAX];
    int i, is_read = 0;

    if (image->serial == 0) {
        image->serial = ++last_serial;
        if (option(OPTION_IMAGE_FILES) && image_find_block(sheet, number, (char *)found, sizeof(found)) == 1) {
            is_read = image_decode_block(sheet, (char *)found, width * height, block);
        }
        if (!is_read) {
            FILE *file = fopen(mod_file(sheet), "rb");

            if (file != NULL) {
                is_read = fseek(file, (long)number * width * height, SEEK_SET) == 0
                          && fread(block, 1, width * height, file) == (size_t)(width * height);
                fclose(file);
            }
        }
        if (is_read && (image->pixels = malloc((size_t)width * height * 4)) != NULL) {
            image->width = width;
            image->height = height;
            for (i = 0; i < width * height; i++) {
                image->pixels[i] = colour_of(shared_palette(), block[i]);
            }
        }
    }
    return image->pixels != NULL ? image : NULL;
}

const struct image *art_logo(int logo)
{
    static struct image logos[LOGOS];

    return logo >= 0 && logo < LOGOS ? load_block(&logos[logo], "compicon.edy", logo, 32, 32) : NULL;
}

const struct image *art_flag(int country)
{
    static struct image flags[COUNTRIES];

    return country >= 0 && country < COUNTRIES ? load_block(&flags[country], "flagpics.edy", country, 64, 32) : NULL;
}

const struct image *art_portrait(int driver)
{
    int id = driver < 0 || driver >= 78 ? -1 : drivers[driver].id;

    if (id < 0 || id >= 78) {
        return NULL; /* the career has made this one up */
    }
    return art_picture(form("news\\df%d.pcx", helmet_number(driver)));
}

void draw_logo_number(int logo, struct area area)
{
    const struct image *image = art_logo(logo);
    float size = area.w < area.h ? area.w : area.h, radius = size / 7;

    area = centred(area, size, size);
    fill_round(area, radius, 0xFFFFFFFF);
    if (image != NULL) {
        draw_image(image, inset(area, size / 16, size / 16), radius * 0.7f, 1);
    }
}

void draw_logo(int team, struct area area)
{
    draw_logo_number(teams[team].logo, area);
}

void draw_flag_of(int country, float x, float y, float height)
{
    const struct image *image = art_flag(country);

    if (image != NULL) {
        draw_image(image, area_of(x, y, height * 1.5f, height), height / 8, 1);
    }
}

void draw_portrait(int driver, struct area area, float radius)
{
    const struct image *image = art_portrait(driver);

    if (image != NULL) {
        draw_image(image, area, radius, 1);
    } else {
        fill_round(area, radius, theme.raised);
        draw_icon_in(ICON_USER_ROUND, area, (area.w < area.h ? area.w : area.h) * 0.6f, theme.faint);
    }
}

void draw_backdrop(const char *name, struct area area, float share)
{
    const struct image *image = art_picture(name);

    fill(area, theme.back);
    if (image != NULL) {
        draw_image(image, area, 0, share);
    }
}
