/* Liveries of the player's own. See livery.h.
 *
 * How the paint of a livery is found. build/livery_probe/model2.py does the same in Python and made the pictures that
 * showed which rules work:
 *
 * - A clean picture (a car alone on a plain ground) carries paint where the 13 liveries differ. Tyres and shadows are
 *   the same everywhere, and stay as they are.
 * - A scene (a car in front of a track or a crowd) carries paint where the colours of the 13 liveries differ a lot.
 * - The paint of the top view falls into groups of like colours, the large ones first and the small accents after
 *   them. The player gives each group a colour, and every colour of the group is shown as bright or as dark as it was.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../platform/mods.h"
#include "../platform/options.h"
#include "../platform/paint.h"
#include "livery.h"
#include "livery_designs.h"
#include "livery_presets.h"

extern unsigned int framebuffer;
extern unsigned char car_pictures[];
extern int picture_area[4];
extern char game_folder[];
extern char media_folder[];

#define COUNT LIVERY_COUNT
#define GROUPS LIVERY_GROUPS

#define TOP_WIDTH 210
#define TOP_HEIGHT 480
#define SCARS_WIDTH 210
#define SCARS_HEIGHT 480
#define SUIT_WIDTH 190
#define SUIT_HEIGHT 460
#define SIDE_WIDTH 128
#define SIDE_HEIGHT 30
#define FRONT_SIZE 64
#define SPRITE_SIZE 8
#define HEADINGS 16
#define SPRITE_BYTES (SPRITE_SIZE * SPRITE_SIZE)
#define SPRITE_FILE (COUNT * HEADINGS * SPRITE_BYTES)
#define SECOND_SPRITE_FILE 0x36b0 /* where tcars16b.edy lies in car_pictures */

#define DARK 110  /* a pixel that is never brighter than this in any livery ... */
#define SAME 48   /* ... and differs by no more than this between liveries is shadow, not paint */
#define CAP 40.0  /* how near a colour must be to a group to belong to it in a clean picture */
#define LEAST 24  /* smaller parts of a scene are specks */

#define MOST (640 * 480) /* the largest picture that load_page_picture draws */
#define PATH 512

struct group {
    int colour; /* the palette index that stands for the group */
    int count;  /* its pixels in the top view */
    int member_count;
    int members[256];
    double least, most; /* how dark and how bright its colours are beside the one that leads it */
};

struct model {
    struct group groups[GROUPS];
    int group_count;
    int total;              /* pixels of paint in the top view */
    int remap[256];         /* palette index to group, -1 for none */
    unsigned char clean[256]; /* 0, or the group + 1 */
    unsigned char scene[256];
    unsigned char target[GROUPS][3];
    int context[2]; /* paint contexts: 0 for clean pictures, 1 for scenes */
    int group_context[GROUPS]; /* one for every group of a design, which is drawn over the clean pictures */
    int group_scene_context[GROUPS]; /* the same for a picture that is a scene, as the helmet is */
};

struct described {
    double hue, chroma, luma;
    int chromatic;
};

struct trial {
    int colour;
    int count;
    int member_count;
    int members[256];
};

struct scene {
    const char *pattern; /* the file of a livery, with %c for its letter */
    const char *prefix;  /* what the file name starts with */
    int letters;
    enum livery_family family;
    int width, height;
    unsigned char *mask;
    int tried;
};

static struct model models[COUNT];

/* What every livery drives: the layout of 1996, which its pictures have, or a design with the colours of its own. */
struct choice {
    int design;                      /* -1 for the layout of 1996 */
    unsigned char target[GROUPS][3]; /* the colours that the groups of the design have */
};

static struct choice choices[COUNT];

/* The pictures that a design is drawn over, each with a map that says which group every pixel of its paint belongs
 * to (0 for none, else the group + 1). A map is made when it is first asked for. */
enum { MAP_TOP, MAP_SCARS, MAP_SUIT, MAP_SIDE, MAP_SPRITE_A, MAP_SPRITE_B, MAP_FRONT, MAP_COUNT };

static unsigned char *maps[LIVERY_DESIGNS][MAP_COUNT];
static unsigned char *maps_of_livery[LIVERY_DESIGNS][MAP_COUNT][COUNT]; /* the maps that differ from livery to livery */
static int shares[LIVERY_DESIGNS][GROUPS]; /* parts per thousand of the paint of the car from above */
static int shares_known[LIVERY_DESIGNS];

/* Which way the car of a sprite of the track drives, for its 16 headings: x to the right and y down. The course of a
 * track gives the heading of a car as 90 degrees plus 22.5 degrees a heading, and the sprite looks that way. */
static const double heading_x[HEADINGS] = { 0.0, -0.38268, -0.70711, -0.92388, -1.0, -0.92388, -0.70711, -0.38268,
                                            0.0, 0.38268, 0.70711, 0.92388, 1.0, 0.92388, 0.70711, 0.38268 };
static const double heading_y[HEADINGS] = { 1.0, 0.92388, 0.70711, 0.38268, 0.0, -0.38268, -0.70711, -0.92388,
                                            -1.0, -0.92388, -0.70711, -0.38268, 0.0, 0.38268, 0.70711, 0.92388 };
static struct described described[256];
static struct trial trials[256]; /* a layout can have many groups before the small ones are merged away */
static unsigned char palette[256][3];
static unsigned char family_palette[768];
static unsigned char *tops[COUNT], *sides[COUNT], *fronts[COUNT], *sprites[2];
static unsigned char *mask_top, *mask_scars, *mask_suit, *mask_front;
static unsigned char *mask_side[COUNT];      /* the paint of the car from the side, without the wheel of each livery */
static unsigned char *mask_sprite[2][COUNT]; /* the paint of the cars on the track, without the tyres of each livery */
static unsigned char *decoded;
static int active;

static const int own_helmets[COUNT] = { 6, 10, 14, 17, 18, 32, 33, 34, 35, 36, 37, 43, 44 }; /* helmet_number */

static struct scene scenes[] = {
    { "tvs\\tyre%c.pcx", "tyre", 1, LIVERY_FAMILY_TYRE, 0, 0, NULL, 0 },
    { "tvs\\end%c.pcx", "end", 1, LIVERY_FAMILY_END, 0, 0, NULL, 0 },
    { "tvs\\over%c.pcx", "over", 1, LIVERY_FAMILY_OVER, 0, 0, NULL, 0 },
    { "tvs\\pits%c.pcx", "pits", 1, LIVERY_FAMILY_PITS, 0, 0, NULL, 0 },
    { "tvs\\spin%c.pcx", "spin", 1, LIVERY_FAMILY_SPIN, 0, 0, NULL, 0 },
    { "tvs\\engb%c.pcx", "engb", 1, LIVERY_FAMILY_ENGB, 0, 0, NULL, 0 },
    { "tvs\\record_%c.pcx", "record_", 1, LIVERY_FAMILY_RECORD, 0, 0, NULL, 0 },
    { "tvs\\tens%c.pcx", "tens", 1, LIVERY_FAMILY_TENS, 0, 0, NULL, 0 },
    { "tvs\\stall%c.pcx", "stall", 1, LIVERY_FAMILY_STALL, 0, 0, NULL, 0 },
    { "news\\13%c%c.pcx", "13", 2, LIVERY_FAMILY_NEWS_WIDE, 0, 0, NULL, 0 },
    { "news\\13%c.pcx", "13", 1, LIVERY_FAMILY_NEWS, 0, 0, NULL, 0 },
    { "news\\leaves%c.pcx", "leaves", 1, LIVERY_FAMILY_LEAVES, 0, 0, NULL, 0 }
};

#define SCENES ((int)(sizeof(scenes) / sizeof(scenes[0])))

static unsigned char *pixels(int count)
{
    return (unsigned char *)calloc((size_t)count, 1);
}

static int absolute(int value)
{
    return value < 0 ? -value : value;
}

static double apart(double value)
{
    return value < 0.0 ? -value : value;
}

static FILE *open_game_file(const char *name)
{
    char path[PATH];
    FILE *file = fopen(mod_file(name), "rb"); /* the game folder is the current directory, unless a mod has the file */

    if (file == NULL && game_folder[0] != 0) {
        snprintf(path, sizeof(path), "%s\\%s", game_folder, name);
        file = fopen(path, "rb");
    }
    if (file == NULL && media_folder[0] != 0) {
        snprintf(path, sizeof(path), "%s%s", media_folder, name);
        file = fopen(path, "rb");
    }
    return file;
}

/* The pixels of a PCX picture as unpack_pcx draws them in the place of the picture. The game reads the data of a row
 * until its columns are full; a run that passes the end of the row is drawn beside the picture, and the next row
 * begins that many places later, so that the rows after such a run drift to the right. */
static int decode_rows(unsigned char *out, int width, int height, const unsigned char *data, int size)
{
    int in = 0, at = 0, row;

    for (row = 0; row < height; row++) {
        int columns = 0, limit = (row + 1) * width;

        while (columns < width) {
            int byte, run;
            if (in >= size) {
                return 0;
            }
            byte = data[in++];
            if ((byte & 0xc0) == 0xc0) {
                run = byte & 0x3f;
                if (in >= size) {
                    return 0;
                }
                byte = data[in++];
                columns += run;
                while (run-- > 0) {
                    if (at < limit) {
                        out[at] = (unsigned char)byte;
                    }
                    at++;
                }
            }
            else {
                columns++;
                if (at < limit) {
                    out[at] = (unsigned char)byte;
                }
                at++;
            }
        }
    }
    return 1;
}

struct pcx {
    int width, height;
    unsigned char *pixels;
};

/* Reads a picture of the game as load_page_picture does: the rows from the header on, and the palette at the end. */
static int read_pcx(const char *name, struct pcx *out)
{
    FILE *file = open_game_file(name);
    unsigned char header[128];
    unsigned char *encoded = NULL;
    long size = 0;
    int ok = 0;

    out->width = out->height = 0;
    out->pixels = NULL;
    if (file == NULL) {
        return 0;
    }
    if (fseek(file, 0, SEEK_END) == 0 && (size = ftell(file)) > 128 + 768 && fseek(file, 0, SEEK_SET) == 0
        && fread(header, 1, sizeof(header), file) == sizeof(header) && header[0] == 0x0a) {
        size_t encoded_size = (size_t)(size - 128 - 768);
        out->width = header[0x42] | (header[0x43] << 8); /* the bytes of a row, which is what the game draws */
        out->height = (header[10] | (header[11] << 8)) - (header[6] | (header[7] << 8)) + 1;
        if (out->width > 0 && out->width <= 640 && out->height > 0 && out->height <= 480
            && (encoded = pixels((int)encoded_size)) != NULL && (out->pixels = pixels(out->width * out->height)) != NULL
            && fread(encoded, 1, encoded_size, file) == encoded_size && fseek(file, size - 768, SEEK_SET) == 0
            && fread(family_palette, 1, sizeof(family_palette), file) == sizeof(family_palette)) {
            ok = decode_rows(out->pixels, out->width, out->height, encoded, (int)encoded_size);
        }
    }
    free(encoded);
    fclose(file);
    if (!ok) {
        free(out->pixels);
        out->pixels = NULL;
    }
    return ok;
}

static void free_family(unsigned char **family)
{
    int livery;

    if (family != NULL) {
        for (livery = 0; livery < COUNT; livery++) {
            free(family[livery]);
        }
        free(family);
    }
}

/* Reads the 13 pictures of a family: name has %d for the livery, or one or two %c for its letter. */
static unsigned char **read_family(const char *name, int letters, int *width, int *height)
{
    unsigned char **family = (unsigned char **)calloc(COUNT, sizeof(unsigned char *));
    char path[128];
    struct pcx pcx;
    int livery;

    if (family == NULL) {
        return NULL;
    }
    for (livery = 0; livery < COUNT; livery++) {
        if (letters == 2) {
            sprintf(path, name, 'A' + livery, 'A' + livery);
        }
        else if (letters == 1) {
            sprintf(path, name, 'A' + livery);
        }
        else {
            sprintf(path, name, livery);
        }
        if (!read_pcx(path, &pcx) || (livery > 0 && (pcx.width != *width || pcx.height != *height))) {
            free(pcx.pixels);
            free_family(family);
            return NULL;
        }
        *width = pcx.width;
        *height = pcx.height;
        family[livery] = pcx.pixels;
    }
    return family;
}

static unsigned char *read_block(const char *name, long offset, int size)
{
    FILE *file = open_game_file(name);
    unsigned char *bytes;

    if (file == NULL) {
        return NULL;
    }
    bytes = pixels(size);
    if (bytes == NULL || fseek(file, offset, SEEK_SET) != 0 || fread(bytes, 1, (size_t)size, file) != (size_t)size) {
        free(bytes);
        bytes = NULL;
    }
    fclose(file);
    return bytes;
}

/* Where a clean picture carries paint: where the liveries differ, unless that is only shadow. */
static void clean_mask(unsigned char **pictures, int width, int height, unsigned char *mask)
{
    int at, size = width * height;

    for (at = 0; at < size; at++) {
        int varying = 0, dark = 1, range = 0, channel, livery;
        for (livery = 1; livery < COUNT; livery++) {
            if (pictures[livery][at] != pictures[0][at]) {
                varying = 1;
            }
        }
        for (channel = 0; channel < 3; channel++) {
            int low = 255, high = 0;
            for (livery = 0; livery < COUNT; livery++) {
                int value = palette[pictures[livery][at]][channel];
                if (value < low) {
                    low = value;
                }
                if (value > high) {
                    high = value;
                }
            }
            if (high > DARK) {
                dark = 0;
            }
            if (high - low > range) {
                range = high - low;
            }
        }
        mask[at] = (unsigned char)(varying && !(dark && range <= SAME));
    }
}

/* The colours of the tyre of the game: the rubber of the tyre, and the mark of its maker in yellow. The teams drew
 * their wheels in these colours in every livery, so they tell the wheel from the paint of the car. */
static const unsigned char tyre_rubber[][3] = {
    { 11, 15, 15 }, { 27, 51, 47 }, { 27, 63, 63 }, { 27, 75, 79 },
    { 55, 83, 79 }, { 67, 99, 91 }, { 83, 115, 107 }
};
static const unsigned char tyre_mark[][3] = {
    { 255, 219, 0 }, { 207, 115, 47 }
};

#define RUBBERS ((int)(sizeof(tyre_rubber) / sizeof(tyre_rubber[0])))
#define MARKS ((int)(sizeof(tyre_mark) / sizeof(tyre_mark[0])))
#define RIM_LEAST 40 /* the least pixels of the rim of a wheel */
#define TYRE 4        /* how thick the tyre is around the rim of a wheel, in pixels */

/* Which colours of the palette are the rubber of the tyre, and which are the mark of its maker. */
static void find_tyre(unsigned char *rubber, unsigned char *mark)
{
    int index, k;

    memset(rubber, 0, 256);
    memset(mark, 0, 256);
    for (index = 0; index < 256; index++) {
        for (k = 0; k < RUBBERS; k++) {
            if (memcmp(palette[index], tyre_rubber[k], 3) == 0) {
                rubber[index] = 1;
            }
        }
        for (k = 0; k < MARKS; k++) {
            if (memcmp(palette[index], tyre_mark[k], 3) == 0) {
                mark[index] = 1;
            }
        }
    }
}

/* The pixels that can be reached from the seeds without leaving the places that may be crossed. They are left in
 * the queue, and how many there are is returned. */
static int flood(int *queue, unsigned char *seen, int width, int height, const int *seeds, int count,
                 const unsigned char *pass)
{
    int first = 0, last = 0, k;

    for (k = 0; k < count; k++) {
        int start = seeds[k];
        if (start < 0 || start >= width * height || seen[start]) {
            continue;
        }
        seen[start] = 1;
        queue[last++] = start;
    }
    while (first < last) {
        int x = queue[first] % width, y = queue[first] / width, dx, dy;
        first++;
        for (dy = -1; dy <= 1; dy++) {
            for (dx = -1; dx <= 1; dx++) {
                int xx = x + dx, yy = y + dy;
                if (dx != 0 && dy != 0) {
                    continue; /* the four ways about are enough */
                }
                if (xx >= 0 && xx < width && yy >= 0 && yy < height && !seen[yy * width + xx]
                    && pass[yy * width + xx]) {
                    seen[yy * width + xx] = 1;
                    queue[last++] = yy * width + xx;
                }
            }
        }
    }
    return last;
}

/* The wheel of the car from the side. The teams drew their wheels differently, so the wheels look like paint that
 * differs from team to team; but a wheel is not paint. The rim of the wheel is the hole that the rubber of the tyre
 * holds, so the wheel is found by it: the rim, and the rubber and the mark of the tyre that are about it. */
static void side_wheel(const unsigned char *picture, int width, int height, unsigned char *wheels)
{
    unsigned char rubber[256], mark[256];
    unsigned char *seen, *pass, *rim, *box, *part;
    int *queue, *seeds;
    int at, pixel, size = width * height, x, y, k, count, rim_count;

    find_tyre(rubber, mark);
    seen = pixels(size);
    pass = pixels(size);
    rim = pixels(size);
    box = pixels(size);
    part = pixels(size);
    queue = (int *)malloc(sizeof(int) * (size_t)size);
    seeds = (int *)malloc(sizeof(int) * (size_t)size);
    memset(wheels, 0, (size_t)size);
    if (seen == NULL || pass == NULL || rim == NULL || box == NULL || part == NULL || queue == NULL || seeds == NULL) {
        free(seen);
        free(pass);
        free(rim);
        free(box);
        free(part);
        free(queue);
        free(seeds);
        return;
    }

    /* the outside of the picture: what its border can reach without the rubber of the tyre */
    for (at = 0; at < size; at++) {
        pass[at] = (unsigned char)(!rubber[picture[at]]);
    }
    memset(seen, 0, size);
    count = 0;
    for (x = 0; x < width; x++) {
        seeds[count++] = x;
        seeds[count++] = (height - 1) * width + x;
    }
    for (y = 0; y < height; y++) {
        seeds[count++] = y * width;
        seeds[count++] = y * width + width - 1;
    }
    flood(queue, seen, width, height, seeds, count, pass);

    /* the holes of the rubber: the rims that the tyres hold */
    memset(rim, 0, size);
    memset(part, 0, size);
    for (at = 0; at < size; at++) {
        rim[at] = (unsigned char)(pass[at] && !seen[at]);
    }
    for (at = 0; at < size; at++) {
        int x0, x1, y0, y1;
        if (!rim[at] || part[at]) {
            continue;
        }
        /* one rim */
        memset(seen, 0, size);
        seeds[0] = at;
        rim_count = flood(queue, seen, width, height, seeds, 1, rim);
        x0 = x1 = at % width;
        y0 = y1 = at / width;
        for (k = 0; k < rim_count; k++) {
            int px = queue[k], xx = px % width, yy = px / width;
            part[px] = 1;
            seeds[k] = px; /* the rim is the seed of the tyre */
            if (xx < x0) {
                x0 = xx;
            }
            if (xx > x1) {
                x1 = xx;
            }
            if (yy < y0) {
                y0 = yy;
            }
            if (yy > y1) {
                y1 = yy;
            }
        }
        if (rim_count < RIM_LEAST || (x1 - x0 + 1) * 5 < (y1 - y0 + 1) * 3
            || (y1 - y0 + 1) * 5 < (x1 - x0 + 1) * 3) {
            continue; /* not the rim of a wheel */
        }
        /* the tyre about the rim */
        memset(box, 0, size);
        for (y = y0 - TYRE; y <= y1 + TYRE; y++) {
            for (x = x0 - TYRE; x <= x1 + TYRE; x++) {
                if (x < 0 || x >= width || y < 0 || y >= height) {
                    continue;
                }
                if (rubber[picture[y * width + x]] || mark[picture[y * width + x]]) {
                    box[y * width + x] = 1;
                }
            }
        }
        memset(seen, 0, size);
        flood(queue, seen, width, height, seeds, rim_count, box);
        for (pixel = 0; pixel < size; pixel++) {
            if (seen[pixel]) {
                wheels[pixel] = 1;
            }
        }
        /* the rim itself, and the inside of it: the rubber that the tyre holds, and the gaps in the drawing of the
         * rim, which the teams left in the colours of their own wheel */
        for (k = 0; k < rim_count; k++) {
            wheels[seeds[k]] = 1;
        }
        for (y = y0; y <= y1; y++) {
            for (x = x0; x <= x1; x++) {
                int at = y * width + x;
                if (rubber[picture[at]] || mark[picture[at]] || rim[at]) {
                    wheels[at] = 1;
                }
            }
        }
    }
    free(seen);
    free(pass);
    free(rim);
    free(box);
    free(part);
    free(queue);
    free(seeds);
}

/* The tyres of the cars on the track. In the pictures of the track the tyre is the only pixel of the rubber of the
 * game; the shadow of the car is the same in every livery, so it is not paint anyway. */
static void sprite_tyres(const unsigned char *picture, int width, int height, unsigned char *tyres)
{
    unsigned char rubber[256], mark[256];
    int at;

    find_tyre(rubber, mark);
    memset(tyres, 0, (size_t)(width * height));
    for (at = 0; at < width * height; at++) {
        if (rubber[picture[at]]) {
            tyres[at] = 1;
        }
    }
}

/* The paint of the car from the side, without the wheel of this livery: the wheel is taken out of the paint, so that
 * the tyre keeps the colours it has in 1996. */
static void side_mask(unsigned char **pictures, int livery, int width, int height, unsigned char *mask)
{
    unsigned char *wheel = pixels(width * height);
    int at;

    if (wheel == NULL) {
        return;
    }
    side_wheel(pictures[livery], width, height, wheel);
    for (at = 0; at < width * height; at++) {
        if (wheel[at]) {
            mask[at] = 0;
        }
    }
    free(wheel);
}

/* The paint of the cars on the track, without the tyres of this livery: the tyres are taken out of the paint, so that
 * the tyre keeps the colours it has in 1996. */
static void sprite_mask(unsigned char **pictures, int livery, int width, int height, unsigned char *mask)
{
    unsigned char *tyres = pixels(width * height);
    int at;

    if (tyres == NULL) {
        return;
    }
    sprite_tyres(pictures[livery], width, height, tyres);
    for (at = 0; at < width * height; at++) {
        if (tyres[at]) {
            mask[at] = 0;
        }
    }
    free(tyres);
}

/* Where pictures carry paint: where their colours are far apart, without the specks. colours has the three bytes
 * of every byte that a picture can hold. The spread is that of the middle half of the pictures, so that the few
 * that are unlike the others do not count; with two pictures it is all that they differ by. */
static void spread_mask(unsigned char **pictures, int count, int width, int height, const unsigned char *colours,
                        unsigned char *mask, int *queue)
{
    int at, size = width * height;
    int low = count / 4, high = count - 1 - count / 4;

    for (at = 0; at < size; at++) {
        int spread = 0, channel, i, j, same = 1;

        for (i = 1; i < count && same; i++) {
            same = pictures[i][at] == pictures[0][at];
        }
        if (same) {
            mask[at] = 0;
            continue;
        }
        for (channel = 0; channel < 3 && spread <= SAME; channel++) {
            int values[COUNT], least = 255, most = 0;

            for (i = 0; i < count; i++) {
                int value = colours[pictures[i][at] * 3 + channel];
                if (value < least) {
                    least = value;
                }
                if (value > most) {
                    most = value;
                }
                values[i] = value;
            }
            if (most - least <= SAME) {
                continue; /* sorting the colours cannot tell of a spread that is not there */
            }
            for (i = 1; i < count; i++) {
                int value = values[i];
                for (j = i; j > 0 && values[j - 1] > value; j--) {
                    values[j] = values[j - 1];
                }
                values[j] = value;
            }
            if (values[high] - values[low] > spread) {
                spread = values[high] - values[low];
            }
        }
        mask[at] = (unsigned char)(spread > SAME);
    }
    /* 1 is paint that has not been looked at, 2 is paint that has. A part that is kept becomes 3, so that its pixels
     * are not looked at again; at the end 3 is paint and all else is none. */
    for (at = 0; at < size; at++) {
        int first = 0, last = 0, k;
        if (mask[at] != 1) {
            continue;
        }
        mask[at] = 2;
        queue[last++] = at;
        while (first < last) {
            int x = queue[first] % width, y = queue[first] / width, dy, dx;
            first++;
            for (dy = -1; dy <= 1; dy++) {
                for (dx = -1; dx <= 1; dx++) {
                    int xx = x + dx, yy = y + dy;
                    if (xx >= 0 && xx < width && yy >= 0 && yy < height && mask[yy * width + xx] == 1) {
                        mask[yy * width + xx] = 2;
                        queue[last++] = yy * width + xx;
                    }
                }
            }
        }
        if (last >= LEAST) {
            for (k = 0; k < last; k++) {
                mask[queue[k]] = 3;
            }
        }
    }
    for (at = 0; at < size; at++) {
        mask[at] = (unsigned char)(mask[at] == 3);
    }
}

/* Where a scene carries paint: where the colours of the liveries are far apart, without the specks. */
static unsigned char *scene_mask(unsigned char **pictures, int width, int height)
{
    int size = width * height;
    unsigned char *mask = pixels(size);
    int *queue = (int *)malloc(sizeof(int) * (size_t)size);

    if (mask == NULL || queue == NULL) {
        free(mask);
        free(queue);
        return NULL;
    }
    spread_mask(pictures, COUNT, width, height, (const unsigned char *)palette, mask, queue);
    free(queue);
    return mask;
}

static void describe(const unsigned char *rgb, struct described *out)
{
    int r = rgb[0], g = rgb[1], b = rgb[2];
    int high = r > g ? (r > b ? r : b) : (g > b ? g : b);
    int low = r < g ? (r < b ? r : b) : (g < b ? g : b);
    double chroma = (double)(high - low);

    out->chroma = chroma;
    out->luma = 0.299 * r + 0.587 * g + 0.114 * b;
    out->chromatic = chroma >= 24;
    out->hue = 0.0;
    if (out->chromatic) {
        double hue;
        if (high == r) {
            hue = 60.0 * ((double)(g - b) / chroma);
        }
        else if (high == g) {
            hue = 60.0 * ((double)(b - r) / chroma) + 120.0;
        }
        else {
            hue = 60.0 * ((double)(r - g) / chroma) + 240.0;
        }
        while (hue < 0.0) {
            hue += 360.0;
        }
        while (hue >= 360.0) {
            hue -= 360.0;
        }
        out->hue = hue;
    }
}

static double hue_gap(double a, double b)
{
    double gap = apart(a - b);

    return gap < 360.0 - gap ? gap : 360.0 - gap;
}

/* How far a colour is from the colour of a group. */
static double nearness(const struct described *a, const struct described *b)
{
    if (a->chromatic && b->chromatic) {
        return hue_gap(a->hue, b->hue) + apart(a->chroma - b->chroma) / 8.0;
    }
    if (!a->chromatic && !b->chromatic) {
        return apart(a->luma - b->luma);
    }
    if (a->chromatic) {
        return apart(a->luma - b->luma) + 90.0 + a->chroma / 2.0;
    }
    return apart(a->luma - b->luma) + 90.0 + b->chroma / 2.0;
}

static void add_group(int *group_count, const int *members, int member_count, const int *counts, int accent)
{
    struct trial *group = &trials[*group_count];
    int i;

    group->colour = members[0]; /* the most frequent; an accent is led by its most saturated colour */
    if (accent) {
        for (i = 1; i < member_count; i++) {
            const struct described *now = &described[members[i]], *led = &described[group->colour];
            if (now->chroma > led->chroma || (now->chroma == led->chroma && counts[members[i]] > counts[group->colour])) {
                group->colour = members[i];
            }
        }
    }
    group->count = 0;
    group->member_count = member_count;
    for (i = 0; i < member_count; i++) {
        group->members[i] = members[i];
        group->count += counts[members[i]];
    }
    (*group_count)++;
}

/* How bright a colour is beside the colour of 1996 that leads its group: the luma of the one over the luma of the
 * other. */
static double shade(const unsigned char *rgb, const unsigned char *reference)
{
    double reference_luma = 0.299 * reference[0] + 0.587 * reference[1] + 0.114 * reference[2];

    return (0.299 * rgb[0] + 0.587 * rgb[1] + 0.114 * rgb[2]) / (reference_luma > 1.0 ? reference_luma : 1.0);
}

/* Finds the groups of a layout from the pixels of its paint in the top view. */
static void analyse(const int *counts, struct model *m)
{
    int order[256], order_count = 0, assigned[256], group_count = 0, members[256];
    int i, j, k, g, changed;
    double total = 0.0;

    for (i = 0; i < 256; i++) {
        assigned[i] = -1;
        m->remap[i] = -1;
        if (counts[i] > 0) {
            order[order_count++] = i;
            total += counts[i];
        }
    }
    for (i = 1; i < order_count; i++) { /* the most frequent first, the lower index of two that are equal */
        int index = order[i];
        for (j = i; j > 0 && counts[order[j - 1]] < counts[index]; j--) {
            order[j] = order[j - 1];
        }
        order[j] = index;
    }
    if (total <= 0.0) {
        m->group_count = 0;
        m->total = 0;
        return;
    }

    for (k = 0; k < order_count; k++) { /* the large colours take what is like them */
        int seed = order[k], member_count = 0;
        if (assigned[seed] != -1 || (double)counts[seed] / total < 0.004) {
            continue;
        }
        for (i = 0; i < order_count; i++) {
            int index = order[i];
            if (assigned[index] != -1) {
                continue;
            }
            if ((described[seed].chromatic && described[index].chromatic
                 && hue_gap(described[index].hue, described[seed].hue) <= 24.0)
                || (!described[seed].chromatic && !described[index].chromatic
                    && apart(described[index].luma - described[seed].luma) <= 56.0)) {
                members[member_count++] = index;
            }
        }
        add_group(&group_count, members, member_count, counts, 0);
        for (i = 0; i < member_count; i++) {
            assigned[members[i]] = group_count - 1;
        }
    }
    for (k = 0; k < order_count; k++) { /* what is left of colour becomes an accent, if it is large enough */
        int seed = order[k], member_count = 0, sum = 0;
        if (assigned[seed] != -1 || !described[seed].chromatic) {
            continue;
        }
        for (i = 0; i < order_count; i++) {
            int index = order[i];
            if (assigned[index] == -1 && described[index].chromatic
                && hue_gap(described[index].hue, described[seed].hue) <= 40.0) {
                members[member_count++] = index;
                sum += counts[index];
            }
        }
        if ((double)sum / total >= 0.005) {
            add_group(&group_count, members, member_count, counts, 1);
            for (i = 0; i < member_count; i++) {
                assigned[members[i]] = group_count - 1;
            }
        }
    }
    if (group_count == 0) { /* nothing was large enough to lead: all of it is one group */
        add_group(&group_count, order, order_count, counts, 0);
        for (i = 0; i < order_count; i++) {
            assigned[order[i]] = 0;
        }
    }
    for (k = 0; k < order_count; k++) { /* the rest goes to the nearest group */
        int index = order[k], best = -1;
        double best_distance = 0.0;
        if (assigned[index] != -1) {
            continue;
        }
        for (g = 0; g < group_count; g++) {
            double distance = nearness(&described[index], &described[trials[g].colour]);
            if (best < 0 || distance < best_distance) {
                best = g;
                best_distance = distance;
            }
        }
        trials[best].members[trials[best].member_count++] = index;
        trials[best].count += counts[index];
        assigned[index] = best;
    }
    for (changed = 1; changed && group_count > 1;) { /* small groups join their nearest neighbour */
        int small = -1, target = -1;
        double best_distance = 0.0;
        changed = 0;
        for (g = 0; g < group_count; g++) {
            if (((double)trials[g].count / total < 0.008 || group_count > GROUPS)
                && (small < 0 || trials[g].count < trials[small].count)) {
                small = g;
            }
        }
        if (small >= 0) {
            for (g = 0; g < group_count; g++) {
                double distance;
                if (g == small) {
                    continue;
                }
                distance = nearness(&described[trials[small].colour], &described[trials[g].colour]);
                if (target < 0 || distance < best_distance) {
                    target = g;
                    best_distance = distance;
                }
            }
            for (i = 0; i < trials[small].member_count; i++) {
                trials[target].members[trials[target].member_count++] = trials[small].members[i];
            }
            trials[target].count += trials[small].count;
            for (g = small; g < group_count - 1; g++) {
                trials[g] = trials[g + 1];
            }
            group_count--;
            changed = 1;
        }
    }
    for (i = 1; i < group_count; i++) { /* the largest first */
        struct trial moved = trials[i];
        for (j = i; j > 0 && trials[j - 1].count < moved.count; j--) {
            trials[j] = trials[j - 1];
        }
        trials[j] = moved;
    }

    m->group_count = group_count < GROUPS ? group_count : GROUPS;
    m->total = (int)total;
    for (g = 0; g < m->group_count; g++) {
        m->groups[g].colour = trials[g].colour;
        m->groups[g].count = trials[g].count;
        m->groups[g].member_count = trials[g].member_count;
        for (i = 0; i < trials[g].member_count; i++) {
            m->groups[g].members[i] = trials[g].members[i];
            m->remap[trials[g].members[i]] = g;
        }
        /* how dark and how bright the paint of the group is in 1996, beside the colour that leads it */
        m->groups[g].least = m->groups[g].most = 1.0;
        for (i = 0; i < m->groups[g].member_count; i++) {
            double k = shade(palette[m->groups[g].members[i]], palette[m->groups[g].colour]);
            if (k < m->groups[g].least) {
                m->groups[g].least = k;
            }
            if (k > m->groups[g].most) {
                m->groups[g].most = k;
            }
        }
    }
}

/* Which group every colour of the palette belongs to. A colour that is in no group joins its nearest one in a scene;
 * in a clean picture only when it is near enough. */
static void classes(const struct model *m, int scene, unsigned char *out)
{
    int index, g;

    out[0] = 0;
    for (index = 1; index < 256; index++) {
        int group = m->remap[index];
        if (group < 0) {
            double best = 0.0;
            group = -1;
            for (g = 0; g < m->group_count; g++) {
                double distance = nearness(&described[index], &described[m->groups[g].colour]);
                if (group < 0 || distance < best) {
                    group = g;
                    best = distance;
                }
            }
            if (group < 0 || (!scene && best > CAP)) {
                group = -1;
            }
        }
        out[index] = (unsigned char)(group < 0 ? 0 : group + 1);
    }
}

/* A colour of a group in the colour the player chose, as bright or as dark as it was beside the colour of 1996. With
 * the group, which a scene gives, it is never brighter or darker than the paint of that group is in 1996. A scene
 * takes every colour of the palette for one of a group, and a colour that is not one of its shades (the highlight of a
 * photograph, the grey of a backdrop, the white of a sponsor) is far brighter or darker than the colour of 1996 that
 * leads the group: without a bound it is shown as white or as black, whatever colour the player chose, and the car
 * of a scene is covered in specks. */
static void recolour(const unsigned char *rgb, const unsigned char *reference, const unsigned char *target,
                     const struct group *group, unsigned char *out)
{
    double k = shade(rgb, reference);
    int channel;

    if (group != NULL) {
        if (k < group->least) {
            k = group->least;
        }
        if (k > group->most) {
            k = group->most;
        }
    }

    for (channel = 0; channel < 3; channel++) {
        double t = target[channel];
        double value = k <= 1.0 ? t * k : t + (255.0 - t) * (1.0 - 1.0 / k);
        if (value < 0.0) {
            value = 0.0;
        }
        if (value > 255.0) {
            value = 255.0;
        }
        out[channel] = (unsigned char)(int)(value + 0.5);
    }
}

static void build_table(int livery, int scene, unsigned int *out)
{
    const struct model *m = &models[livery];
    const unsigned char *belongs = scene ? m->scene : m->clean;
    int index;

    for (index = 0; index < 256; index++) {
        const unsigned char *rgb = palette[index];
        out[index] = paint_colour(rgb[0], rgb[1], rgb[2]);
        if (index != 0 && belongs[index] != 0) {
            int group = belongs[index] - 1;
            const unsigned char *reference = palette[m->groups[group].colour];
            if (memcmp(m->target[group], reference, 3) != 0) {
                unsigned char shown[3];
                recolour(rgb, reference, m->target[group], scene ? &m->groups[group] : NULL, shown);
                out[index] = paint_colour(shown[0], shown[1], shown[2]);
            }
        }
    }
}

/* ---- the designs, the layouts that are not of 1996 ---- */

/* Which group of a design a point of the paint belongs to: the first rule that holds, or the body. */
static int design_group(const struct livery_design *d, double u, double w)
{
    int i;

    for (i = 0; i < d->rules; i++) {
        const struct livery_rule *r = &d->rule[i];
        double along = u + r->slope * w;

        if (along >= r->u0 && along < r->u1 && w >= r->w0 && w < r->w1) {
            return r->group;
        }
    }
    return 0;
}

struct paint_box {
    int x0, y0, x1, y1;
};

/* Where the paint of a picture begins and ends, which is the frame of the car in it. */
static void find_box(const unsigned char *mask, int width, int height, struct paint_box *box)
{
    int x, y, at = 0;

    box->x0 = width;
    box->y0 = height;
    box->x1 = -1;
    box->y1 = -1;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++, at++) {
            if (mask[at]) {
                if (x < box->x0) {
                    box->x0 = x;
                }
                if (x > box->x1) {
                    box->x1 = x;
                }
                if (y < box->y0) {
                    box->y0 = y;
                }
                if (y > box->y1) {
                    box->y1 = y;
                }
            }
        }
    }
}

/* The map of a design for a family of pictures: which group every pixel of their paint belongs to. */
static unsigned char *build_map(int design, int which, int livery)
{
    const struct livery_design *d = &livery_designs[design];
    const unsigned char *mask;
    unsigned char *map;
    struct paint_box box;
    int width, height, x, y, at, heading;

    switch (which) {
    case MAP_TOP:
        mask = mask_top;
        width = TOP_WIDTH;
        height = TOP_HEIGHT;
        break;
    case MAP_SCARS:
        mask = mask_scars;
        width = SCARS_WIDTH;
        height = SCARS_HEIGHT;
        break;
    case MAP_SUIT:
        mask = mask_suit;
        width = SUIT_WIDTH;
        height = SUIT_HEIGHT;
        break;
    case MAP_SIDE:
        mask = mask_side[livery];
        width = SIDE_WIDTH;
        height = SIDE_HEIGHT;
        break;
    case MAP_FRONT:
        mask = mask_front;
        width = height = FRONT_SIZE;
        break;
    default:
        mask = mask_sprite[which == MAP_SPRITE_B][livery];
        width = SPRITE_SIZE;
        height = HEADINGS * SPRITE_SIZE;
        break;
    }
    if (mask == NULL || (map = pixels(width * height)) == NULL) {
        return NULL;
    }
    if (which == MAP_SPRITE_A || which == MAP_SPRITE_B) {
        /* A sprite looks along its heading: u is how far along that way the pixel lies, w how far beside it. */
        for (heading = 0; heading < HEADINGS; heading++) {
            const unsigned char *part = mask + heading * SPRITE_BYTES;
            unsigned char *out = map + heading * SPRITE_BYTES;
            double fx = heading_x[heading], fy = heading_y[heading];
            double low = 0.0, high = 0.0, most = 0.0;
            int first = 1;

            for (y = 0; y < SPRITE_SIZE; y++) {
                for (x = 0; x < SPRITE_SIZE; x++) {
                    double along, across;
                    if (!part[y * SPRITE_SIZE + x]) {
                        continue;
                    }
                    along = (x - 3.5) * fx + (y - 3.5) * fy;
                    across = apart((x - 3.5) * fy - (y - 3.5) * fx);
                    if (first) {
                        low = high = along;
                        most = across;
                        first = 0;
                    }
                    else {
                        if (along < low) {
                            low = along;
                        }
                        if (along > high) {
                            high = along;
                        }
                        if (across > most) {
                            most = across;
                        }
                    }
                }
            }
            for (y = 0; y < SPRITE_SIZE; y++) {
                for (x = 0; x < SPRITE_SIZE; x++) {
                    double along, across;
                    if (!part[y * SPRITE_SIZE + x]) {
                        continue;
                    }
                    along = (x - 3.5) * fx + (y - 3.5) * fy;
                    across = apart((x - 3.5) * fy - (y - 3.5) * fx);
                    out[y * SPRITE_SIZE + x] = (unsigned char)(design_group(d, high > low ? (along - low) / (high - low) : 0.5,
                                                                           most > 0.0 ? across / most : 0.0) + 1);
                }
            }
        }
    }
    else {
        find_box(mask, width, height, &box);
        for (y = 0, at = 0; y < height; y++) {
            for (x = 0; x < width; x++, at++) {
                double u, w;

                if (!mask[at]) {
                    continue;
                }
                if (which == MAP_SIDE) { /* the side of the car: u along it, w from the top of the car to the floor */
                    u = box.x1 > box.x0 ? (double)(x - box.x0) / (box.x1 - box.x0) : 0.5;
                    w = box.y1 > box.y0 ? (double)(y - box.y0) / (box.y1 - box.y0) : 0.5;
                }
                else { /* from above, the suit and the helmet: u down the picture, w from the spine outwards */
                    u = box.y1 > box.y0 ? (double)(y - box.y0) / (box.y1 - box.y0) : 0.5;
                    w = box.x1 > box.x0 ? apart(x - (box.x0 + box.x1) / 2.0) / ((box.x1 - box.x0) / 2.0) : 0.0;
                }
                map[at] = (unsigned char)(design_group(d, u, w) + 1);
            }
        }
    }
    return map;
}

static const unsigned char *design_map(int design, int which, int heading, int livery)
{
    if (which == MAP_SIDE || which == MAP_SPRITE_A || which == MAP_SPRITE_B) {
        /* the wheels are in a different place in every livery, so the map of a design is one for every livery */
        if (maps_of_livery[design][which][livery] == NULL) {
            maps_of_livery[design][which][livery] = build_map(design, which, livery);
        }
        if (maps_of_livery[design][which][livery] == NULL) {
            return NULL;
        }
        return which == MAP_SPRITE_A || which == MAP_SPRITE_B
                   ? maps_of_livery[design][which][livery] + heading * SPRITE_BYTES
                   : maps_of_livery[design][which][livery];
    }
    if (maps[design][which] == NULL) {
        maps[design][which] = build_map(design, which, livery);
    }
    if (maps[design][which] == NULL) {
        return NULL;
    }
    return maps[design][which];
}

/* How much of the paint of the car from above every group of a design has. */
static void design_shares(int design)
{
    const unsigned char *map;
    int counts[GROUPS], at, group, total = 0;

    if (shares_known[design]) {
        return;
    }
    memset(counts, 0, sizeof(counts));
    if ((map = design_map(design, MAP_TOP, 0, 0)) != NULL) {
        for (at = 0; at < TOP_WIDTH * TOP_HEIGHT; at++) {
            if (map[at] != 0 && map[at] <= GROUPS) {
                counts[map[at] - 1]++;
                total++;
            }
        }
    }
    for (group = 0; group < GROUPS; group++) {
        shares[design][group] = total > 0 ? counts[group] * 1000 / total : 0;
    }
    shares_known[design] = 1;
}

/* The colours that a design shows one of its groups in: every colour of the palette takes the colour of the group, as
 * bright or as dark as it was beside the colour of 1996 of the group it belongs to. With scene set, which the picture
 * of the helmet is, no colour is brighter or darker than the paint of its group is in 1996. */
static void design_table(int livery, int group, int scene, unsigned int *out)
{
    const struct model *m = &models[livery];
    const unsigned char *target = choices[livery].target[group];
    int index;

    for (index = 0; index < 256; index++) {
        const unsigned char *rgb = palette[index];
        out[index] = paint_colour(rgb[0], rgb[1], rgb[2]);
        if (index != 0 && m->scene[index] != 0) {
            int base = m->scene[index] - 1;
            const unsigned char *reference = palette[m->groups[base].colour];
            unsigned char shown[3];
            recolour(rgb, reference, target, scene ? &m->groups[base] : NULL, shown);
            out[index] = paint_colour(shown[0], shown[1], shown[2]);
        }
    }
}

/* The colours that a design shows a scene in: every colour takes the colour of the group that the design gives to
 * the group of 1996 it belongs to. */
static void design_scene_table(int livery, unsigned int *out)
{
    const struct model *m = &models[livery];
    const struct livery_design *d = &livery_designs[choices[livery].design];
    int index;

    for (index = 0; index < 256; index++) {
        const unsigned char *rgb = palette[index];
        out[index] = paint_colour(rgb[0], rgb[1], rgb[2]);
        if (index != 0 && m->scene[index] != 0) {
            int base = m->scene[index] - 1;
            int group = d->scene[base] < d->groups ? d->scene[base] : 0;
            const unsigned char *reference = palette[m->groups[base].colour];
            unsigned char shown[3];
            recolour(rgb, reference, choices[livery].target[group], &m->groups[base], shown);
            out[index] = paint_colour(shown[0], shown[1], shown[2]);
        }
    }
}

/* A picture was drawn whose paint belongs to a design: every group marks its own pixels. The first group takes the
 * marks of the pixels of no group away, as a picture drawn with one mask does. */
static void design_drawn(int livery, int scene, const unsigned char *picture, const unsigned char *map, int x, int y,
                         int width, int height, int stride, int step, int transparent)
{
    const struct livery_design *d = &livery_designs[choices[livery].design];
    const int *contexts = scene ? models[livery].group_scene_context : models[livery].group_context;
    int group;

    if (map == NULL) {
        paint_drawn((unsigned char *)framebuffer, x, y, width * step, height * step, 0, picture, stride, NULL, step,
                    transparent);
        return;
    }
    for (group = 0; group < d->groups; group++) {
        paint_drawn_group((unsigned char *)framebuffer, x, y, width * step, height * step, contexts[group], picture,
                          stride, map, group, step, transparent, group == 0);
    }
}

static void reset_targets(int livery)
{
    struct model *m = &models[livery];
    int group;

    for (group = 0; group < m->group_count; group++) {
        memcpy(m->target[group], palette[m->groups[group].colour], 3);
    }
}

/* Brings the paint contexts of a layout in line with its colours. */
static void refresh(int livery)
{
    struct model *m = &models[livery];
    int scene, group;

    if (choices[livery].design >= 0) {
        /* A design is drawn over the pictures of the livery: one context for every group of its paint, and one for
         * the scenes, which show the groups of 1996 in the colours of the design. */
        unsigned int colours[256];

        for (group = 0; group < GROUPS; group++) {
            int k;

            if (group < livery_designs[choices[livery].design].groups) {
                for (k = 0; k < 2; k++) { /* the clean pictures, and the picture of the helmet, which is a scene */
                    int *context = k == 0 ? &m->group_context[group] : &m->group_scene_context[group];

                    design_table(livery, group, k, colours);
                    if (*context == 0) {
                        *context = paint_context_open(colours);
                    }
                    else {
                        paint_context_set(*context, colours);
                    }
                }
            }
            else {
                for (k = 0; k < 2; k++) {
                    int *context = k == 0 ? &m->group_context[group] : &m->group_scene_context[group];

                    if (*context != 0) {
                        paint_context_close(*context);
                        *context = 0;
                    }
                }
            }
        }
        design_scene_table(livery, colours);
        if (m->context[1] == 0) {
            m->context[1] = paint_context_open(colours);
        }
        else {
            paint_context_set(m->context[1], colours);
        }
        if (m->context[0] != 0) {
            paint_context_close(m->context[0]);
            m->context[0] = 0;
        }
        return;
    }
    for (group = 0; group < GROUPS; group++) {
        if (m->group_context[group] != 0) {
            paint_context_close(m->group_context[group]);
            m->group_context[group] = 0;
        }
    }
    for (scene = 0; scene < 2; scene++) {
        if (livery_is_custom(livery)) {
            unsigned int colours[256];
            build_table(livery, scene, colours);
            if (models[livery].context[scene] == 0) {
                models[livery].context[scene] = paint_context_open(colours);
            }
            else {
                paint_context_set(models[livery].context[scene], colours);
            }
        }
        else if (models[livery].context[scene] != 0) {
            paint_context_close(models[livery].context[scene]);
            models[livery].context[scene] = 0;
        }
    }
}

void livery_close(void)
{
    int livery, k, design;

    livery_movie_stop();
    for (livery = 0; livery < COUNT; livery++) {
        free(tops[livery]);
        free(sides[livery]);
        free(fronts[livery]);
        tops[livery] = sides[livery] = fronts[livery] = NULL;
        for (k = 0; k < 2; k++) {
            if (models[livery].context[k] != 0) {
                paint_context_close(models[livery].context[k]);
            }
        }
        for (k = 0; k < GROUPS; k++) {
            if (models[livery].group_context[k] != 0) {
                paint_context_close(models[livery].group_context[k]);
            }
            if (models[livery].group_scene_context[k] != 0) {
                paint_context_close(models[livery].group_scene_context[k]);
            }
        }
        memset(&models[livery], 0, sizeof(models[livery]));
        memset(&choices[livery], 0, sizeof(choices[livery]));
        choices[livery].design = -1;
    }
    for (design = 0; design < LIVERY_DESIGNS; design++) {
        for (k = 0; k < MAP_COUNT; k++) {
            free(maps[design][k]);
            maps[design][k] = NULL;
            for (livery = 0; livery < COUNT; livery++) {
                free(maps_of_livery[design][k][livery]);
                maps_of_livery[design][k][livery] = NULL;
            }
        }
        shares_known[design] = 0;
    }
    for (k = 0; k < 2; k++) {
        free(sprites[k]);
        sprites[k] = NULL;
        for (livery = 0; livery < COUNT; livery++) {
            free(mask_sprite[k][livery]);
            mask_sprite[k][livery] = NULL;
        }
    }
    free(mask_top);
    free(mask_scars);
    free(mask_suit);
    free(mask_front);
    for (livery = 0; livery < COUNT; livery++) {
        free(mask_side[livery]);
        mask_side[livery] = NULL;
    }
    free(decoded);
    mask_top = mask_scars = mask_suit = mask_front = decoded = NULL;
    for (k = 0; k < SCENES; k++) {
        free(scenes[k].mask);
        scenes[k].mask = NULL;
        scenes[k].width = scenes[k].height = 0;
        scenes[k].tried = 0;
    }
    active = 0;
}

int livery_open(void)
{
    unsigned char **family;
    int width, height, livery, heading, k;

    if (active) {
        return 1;
    }
    if (!option(OPTION_LIVERY_EDITOR) || (decoded = pixels(MOST)) == NULL) {
        return 0;
    }
    for (livery = 0; livery < COUNT; livery++) {
        memset(&choices[livery], 0, sizeof(choices[livery]));
        choices[livery].design = -1;
    }

    family = read_family("cars\\carovr%d.pcx", 0, &width, &height);
    if (family == NULL || width != TOP_WIDTH || height != TOP_HEIGHT || (mask_top = pixels(TOP_WIDTH * TOP_HEIGHT)) == NULL) {
        free_family(family);
        livery_close();
        return 0;
    }
    memcpy(palette, family_palette, sizeof(palette));
    for (livery = 0; livery < COUNT; livery++) {
        tops[livery] = family[livery];
    }
    free(family);
    clean_mask(tops, TOP_WIDTH, TOP_HEIGHT, mask_top);

    for (k = 0; k < 256; k++) {
        describe(palette[k], &described[k]);
    }
    for (livery = 0; livery < COUNT; livery++) {
        struct model *m = &models[livery];
        int counts[256], at;
        memset(counts, 0, sizeof(counts));
        for (at = 0; at < TOP_WIDTH * TOP_HEIGHT; at++) {
            if (mask_top[at] && tops[livery][at] != 0) {
                counts[tops[livery][at]]++;
            }
        }
        analyse(counts, m);
        classes(m, 0, m->clean);
        classes(m, 1, m->scene);
        reset_targets(livery);
    }

    family = read_family("cars\\scars%d.pcx", 0, &width, &height);
    if (family == NULL || width != SCARS_WIDTH || height != SCARS_HEIGHT
        || (mask_scars = pixels(SCARS_WIDTH * SCARS_HEIGHT)) == NULL) {
        free_family(family);
        livery_close();
        return 0;
    }
    clean_mask(family, SCARS_WIDTH, SCARS_HEIGHT, mask_scars);
    free_family(family);

    family = read_family("cars\\suitcl%d.pcx", 0, &width, &height);
    if (family == NULL || width != SUIT_WIDTH || height != SUIT_HEIGHT
        || (mask_suit = pixels(SUIT_WIDTH * SUIT_HEIGHT)) == NULL) {
        free_family(family);
        livery_close();
        return 0;
    }
    clean_mask(family, SUIT_WIDTH, SUIT_HEIGHT, mask_suit);
    free_family(family);

    for (livery = 0; livery < COUNT; livery++) {
        if ((sides[livery] = read_block("resulcar.edy", (long)livery * SIDE_WIDTH * SIDE_HEIGHT, SIDE_WIDTH * SIDE_HEIGHT)) == NULL
            || (mask_side[livery] = pixels(SIDE_WIDTH * SIDE_HEIGHT)) == NULL) {
            livery_close();
            return 0;
        }
    }
    /* the paint of the car from the side is found once, and the wheel of every livery is taken out of its own copy
     * of it, so that the paint of a livery is its own */
    clean_mask(sides, SIDE_WIDTH, SIDE_HEIGHT, mask_side[0]);
    for (livery = 1; livery < COUNT; livery++) {
        memcpy(mask_side[livery], mask_side[0], SIDE_WIDTH * SIDE_HEIGHT);
    }
    for (livery = 0; livery < COUNT; livery++) {
        side_mask(sides, livery, SIDE_WIDTH, SIDE_HEIGHT, mask_side[livery]);
    }

    for (k = 0; k < 2; k++) {
        if ((sprites[k] = read_block(k == 0 ? "tcars16a.edy" : "tcars16b.edy", 0, SPRITE_FILE)) == NULL) {
            livery_close();
            return 0;
        }
        for (livery = 0; livery < COUNT; livery++) {
            if ((mask_sprite[k][livery] = pixels(HEADINGS * SPRITE_BYTES)) == NULL) {
                livery_close();
                return 0;
            }
        }
        for (heading = 0; heading < HEADINGS; heading++) {
            unsigned char *row[COUNT];
            for (livery = 0; livery < COUNT; livery++) {
                row[livery] = sprites[k] + (livery * HEADINGS + heading) * SPRITE_BYTES;
            }
            clean_mask(row, SPRITE_SIZE, SPRITE_SIZE, mask_sprite[k][0] + heading * SPRITE_BYTES);
            for (livery = 1; livery < COUNT; livery++) {
                memcpy(mask_sprite[k][livery] + heading * SPRITE_BYTES, mask_sprite[k][0] + heading * SPRITE_BYTES,
                       SPRITE_BYTES);
            }
            for (livery = 0; livery < COUNT; livery++) {
                sprite_mask(row, livery, SPRITE_SIZE, SPRITE_SIZE, mask_sprite[k][livery] + heading * SPRITE_BYTES);
            }
        }
    }

    for (livery = 0; livery < COUNT; livery++) {
        if ((fronts[livery] = read_block("helm1.edy", (long)own_helmets[livery] * FRONT_SIZE * FRONT_SIZE, FRONT_SIZE * FRONT_SIZE)) == NULL) {
            livery_close();
            return 0;
        }
    }
    if ((mask_front = scene_mask(fronts, FRONT_SIZE, FRONT_SIZE)) == NULL) {
        livery_close();
        return 0;
    }

    active = 1;
    return 1;
}

int livery_active(void)
{
    return active;
}

/* How many groups of paint the layout of a livery has. */
static int layout_groups(int livery)
{
    return choices[livery].design < 0 ? models[livery].group_count : livery_designs[choices[livery].design].groups;
}

int livery_layout(int livery)
{
    if (!active || livery < 0 || livery >= COUNT) {
        return -1;
    }
    return choices[livery].design < 0 ? livery : COUNT + choices[livery].design;
}

int livery_set_layout(int livery, int layout)
{
    int group;

    if (!active || livery < 0 || livery >= COUNT || layout < 0 || layout >= LIVERY_LAYOUTS) {
        return 0;
    }
    if (layout < COUNT) {
        choices[livery].design = -1; /* the layout of 1996, which the pictures of this livery have */
    }
    else {
        choices[livery].design = layout - COUNT;
        for (group = 0; group < GROUPS; group++) {
            memcpy(choices[livery].target[group], livery_designs[choices[livery].design].colour[group], 3);
        }
    }
    refresh(livery);
    return 1;
}

const char *livery_layout_name(int layout)
{
    return layout >= COUNT && layout < LIVERY_LAYOUTS ? livery_designs[layout - COUNT].name : "";
}

int livery_group_count(int livery)
{
    return active && livery >= 0 && livery < COUNT ? layout_groups(livery) : 0;
}

int livery_group_share(int livery, int group)
{
    const struct model *m;

    if (!active || livery < 0 || livery >= COUNT || group < 0 || group >= layout_groups(livery)) {
        return 0;
    }
    if (choices[livery].design >= 0) {
        design_shares(choices[livery].design);
        return shares[choices[livery].design][group];
    }
    m = &models[livery];
    return m->total > 0 ? m->groups[group].count * 1000 / m->total : 0;
}

static int group_colour(const unsigned char *rgb, int *red, int *green, int *blue)
{
    if (red != NULL) {
        *red = rgb[0];
    }
    if (green != NULL) {
        *green = rgb[1];
    }
    if (blue != NULL) {
        *blue = rgb[2];
    }
    return 1;
}

int livery_group_shades(int livery, int group, double *least, double *most)
{
    if (!active || livery < 0 || livery >= COUNT || group < 0 || group >= models[livery].group_count) {
        return 0;
    }
    if (least != NULL) {
        *least = models[livery].groups[group].least;
    }
    if (most != NULL) {
        *most = models[livery].groups[group].most;
    }
    return 1;
}

int livery_group_colour(int livery, int group, int *red, int *green, int *blue)
{
    if (!active || livery < 0 || livery >= COUNT || group < 0 || group >= layout_groups(livery)) {
        return 0;
    }
    return group_colour(choices[livery].design < 0 ? models[livery].target[group] : choices[livery].target[group], red,
                        green, blue);
}

int livery_group_original(int livery, int group, int *red, int *green, int *blue)
{
    if (!active || livery < 0 || livery >= COUNT || group < 0 || group >= layout_groups(livery)) {
        return 0;
    }
    if (choices[livery].design >= 0) {
        return group_colour(livery_designs[choices[livery].design].colour[group], red, green, blue);
    }
    return group_colour(palette[models[livery].groups[group].colour], red, green, blue);
}

int livery_is_custom(int livery)
{
    const struct model *m;
    int group;

    if (!active || livery < 0 || livery >= COUNT) {
        return 0;
    }
    if (choices[livery].design >= 0) {
        return 1; /* a design is never the livery of 1996 */
    }
    m = &models[livery];
    for (group = 0; group < m->group_count; group++) {
        if (memcmp(m->target[group], palette[m->groups[group].colour], 3) != 0) {
            return 1;
        }
    }
    return 0;
}

int livery_custom_count(void)
{
    int livery, count = 0;

    for (livery = 0; livery < COUNT; livery++) {
        count += livery_is_custom(livery);
    }
    return count;
}

int livery_set_colour(int livery, int group, int red, int green, int blue)
{
    unsigned char *target;

    if (!active || livery < 0 || livery >= COUNT || group < 0 || group >= layout_groups(livery)
        || red < 0 || red > 255 || green < 0 || green > 255 || blue < 0 || blue > 255) {
        return 0;
    }
    target = choices[livery].design < 0 ? models[livery].target[group] : choices[livery].target[group];
    target[0] = (unsigned char)red;
    target[1] = (unsigned char)green;
    target[2] = (unsigned char)blue;
    refresh(livery);
    return 1;
}

void livery_reset(int livery)
{
    int group;

    if (!active || livery < 0 || livery >= COUNT) {
        return;
    }
    if (choices[livery].design >= 0) {
        for (group = 0; group < GROUPS; group++) {
            memcpy(choices[livery].target[group], livery_designs[choices[livery].design].colour[group], 3);
        }
    }
    else {
        reset_targets(livery);
    }
    refresh(livery);
}

void livery_reset_all(void)
{
    int livery;

    for (livery = 0; livery < COUNT; livery++) {
        choices[livery].design = -1; /* back to the layout and the colours of 1996 */
        livery_reset(livery);
    }
}

int livery_palette_colour(int index, int *red, int *green, int *blue)
{
    return active && index >= 0 && index < 256 ? group_colour(palette[index], red, green, blue) : 0;
}

int livery_palette_index(int red, int green, int blue)
{
    int index, best = 0, best_distance = 0;

    if (!active) {
        return -1;
    }
    for (index = 0; index < 256; index++) {
        int distance = absolute(palette[index][0] - red) + absolute(palette[index][1] - green) + absolute(palette[index][2] - blue);
        if (index == 0 || distance < best_distance) {
            best = index;
            best_distance = distance;
        }
    }
    return best;
}

const char *livery_preset_name(int preset)
{
    return preset >= 0 && preset < LIVERY_PRESETS ? livery_presets[preset].name : "";
}

int livery_preset_year(int preset)
{
    return preset >= 0 && preset < LIVERY_PRESETS ? livery_presets[preset].year : 0;
}

int livery_preset_layout(int preset)
{
    return preset >= 0 && preset < LIVERY_PRESETS ? livery_presets[preset].layout : -1;
}

/* A group takes the colour that goes with the colour nearest to `from`, which is the one of 1996 that the group
 * has, or the one that a design gives it. */
static int set_from_pair(int livery, const unsigned char *from, const unsigned char *to)
{
    struct model *m = &models[livery];
    int group, best = -1, best_distance = 91;

    for (group = 0; group < layout_groups(livery); group++) {
        const unsigned char *reference = choices[livery].design < 0
            ? palette[m->groups[group].colour] : livery_designs[choices[livery].design].colour[group];
        int distance = absolute(reference[0] - from[0]) + absolute(reference[1] - from[1]) + absolute(reference[2] - from[2]);
        if (distance < best_distance) {
            best = group;
            best_distance = distance;
        }
    }
    if (best < 0) {
        return 0;
    }
    memcpy(choices[livery].design < 0 ? m->target[best] : choices[livery].target[best], to, 3);
    return 1;
}

int livery_apply_preset(int livery, int preset)
{
    int pair, found = 0, layout;

    if (!active || livery < 0 || livery >= COUNT || preset < 0 || preset >= LIVERY_PRESETS) {
        return 0;
    }
    layout = livery_presets[preset].layout;
    if (layout >= COUNT && layout < LIVERY_LAYOUTS) {
        /* A design: the pairs are its groups, the first pair the body, and the livery drives the design from now on. */
        int groups = livery_designs[layout - COUNT].groups;

        livery_set_layout(livery, layout);
        for (pair = 0; pair < livery_presets[preset].pairs && pair < groups; pair++) {
            memcpy(choices[livery].target[pair], livery_presets[preset].colour[pair] + 3, 3);
            found++;
        }
        refresh(livery);
        return found;
    }
    choices[livery].design = -1;
    reset_targets(livery);
    for (pair = 0; pair < livery_presets[preset].pairs; pair++) {
        found += set_from_pair(livery, livery_presets[preset].colour[pair], livery_presets[preset].colour[pair] + 3);
    }
    refresh(livery);
    return found;
}

const unsigned char *livery_view(int view, int livery, int heading, int *width, int *height, const unsigned char **mask)
{
    int design;

    *width = *height = 0;
    *mask = NULL;
    if (!active || livery < 0 || livery >= COUNT) {
        return NULL;
    }
    design = choices[livery].design;
    switch (view) {
    case LIVERY_VIEW_TOP:
        *width = TOP_WIDTH;
        *height = TOP_HEIGHT;
        *mask = design >= 0 ? design_map(design, MAP_TOP, 0, livery) : mask_top;
        return tops[livery];
    case LIVERY_VIEW_SIDE:
        *width = SIDE_WIDTH;
        *height = SIDE_HEIGHT;
        *mask = design >= 0 ? design_map(design, MAP_SIDE, 0, livery) : mask_side[livery];
        return sides[livery];
    case LIVERY_VIEW_FRONT:
        *width = *height = FRONT_SIZE;
        *mask = design >= 0 ? design_map(design, MAP_FRONT, 0, livery) : mask_front;
        return fronts[livery];
    case LIVERY_VIEW_SPRITE_A:
    case LIVERY_VIEW_SPRITE_B:
        if (heading < 0 || heading >= HEADINGS) {
            return NULL;
        }
        *width = *height = SPRITE_SIZE;
        *mask = design >= 0 ? design_map(design, view == LIVERY_VIEW_SPRITE_B ? MAP_SPRITE_B : MAP_SPRITE_A, heading,
                                        livery)
                            : mask_sprite[view == LIVERY_VIEW_SPRITE_B][livery] + heading * SPRITE_BYTES;
        return sprites[view == LIVERY_VIEW_SPRITE_B] + (livery * HEADINGS + heading) * SPRITE_BYTES;
    }
    return NULL;
}

/* What livery_picture_drawn marks, as colours: a pixel of paint takes the colour of its group, as bright or as dark as
 * it was; every other pixel stays as the palette has it; a byte of 0 is see-through. */
int livery_view_pixels(int view, int livery, int heading, unsigned int *out, int *width, int *height)
{
    const unsigned char *picture, *mask;
    unsigned int table[256], groups[GROUPS][256];
    int w = 0, h = 0, design, scene, at;

    *width = *height = 0;
    if ((picture = livery_view(view, livery, heading, &w, &h, &mask)) == NULL) {
        return 0;
    }
    *width = w;
    *height = h;
    if (out == NULL) {
        return 1;
    }
    design = choices[livery].design;
    scene = view == LIVERY_VIEW_FRONT; /* the helmet stands in front of other things, as a scene does */
    if (design >= 0) {
        for (at = 0; at < livery_designs[design].groups && at < GROUPS; at++) {
            design_table(livery, at, scene, groups[at]);
        }
    }
    else {
        build_table(livery, scene, table);
    }
    for (at = 0; at < w * h; at++) {
        int byte = picture[at], group = mask != NULL ? mask[at] : 0;
        unsigned int colour = paint_colour(palette[byte][0], palette[byte][1], palette[byte][2]);

        if (byte == 0) {
            out[at] = 0;
            continue;
        }
        if (design >= 0) {
            if (group > 0 && group <= GROUPS) {
                colour = groups[group - 1][byte];
            }
        }
        else if (mask == NULL || group != 0) {
            colour = table[byte];
        }
        out[at] = 0xFF000000 | colour;
    }
    return 1;
}

static void build_scene(struct scene *s)
{
    unsigned char **family;
    int width = 0, height = 0;

    s->tried = 1;
    family = read_family(s->pattern, s->letters, &width, &height);
    if (family != NULL) {
        s->mask = scene_mask(family, width, height);
        s->width = width;
        s->height = height;
        free_family(family);
    }
}

const unsigned char *livery_scene_mask(enum livery_family family, int *width, int *height)
{
    int k;

    *width = *height = 0;
    if (!active) {
        return NULL;
    }
    for (k = 0; k < SCENES; k++) {
        if (scenes[k].family == family) {
            if (!scenes[k].tried) {
                build_scene(&scenes[k]);
            }
            *width = scenes[k].width;
            *height = scenes[k].height;
            return scenes[k].mask;
        }
    }
    return NULL;
}

unsigned char *livery_scene_picture(enum livery_family family, int livery, int *width, int *height)
{
    char path[128];
    struct pcx pcx;
    int k;

    *width = *height = 0;
    if (!active || livery < 0 || livery >= COUNT) {
        return NULL;
    }
    for (k = 0; k < SCENES; k++) {
        if (scenes[k].family == family) {
            if (scenes[k].letters == 2) {
                sprintf(path, scenes[k].pattern, 'A' + livery, 'A' + livery);
            }
            else {
                sprintf(path, scenes[k].pattern, 'A' + livery);
            }
            if (!read_pcx(path, &pcx)) {
                return NULL;
            }
            *width = pcx.width;
            *height = pcx.height;
            return pcx.pixels;
        }
    }
    return NULL;
}

static int livery_context(int livery, int scene)
{
    return active && livery >= 0 && livery < COUNT ? models[livery].context[scene ? 1 : 0] : 0;
}

void livery_table(int livery, int scene, unsigned int *colours)
{
    if (active && livery >= 0 && livery < COUNT && colours != NULL) {
        if (choices[livery].design >= 0) {
            /* A design has no table for a picture of the car: its map says which group every pixel is. A scene shows
             * the groups of 1996 in the groups the design gives them. */
            design_scene_table(livery, colours);
        }
        else {
            build_table(livery, scene, colours);
        }
    }
}

void livery_picture_drawn(int livery, int scene, const unsigned char *picture, const unsigned char *mask, int x, int y,
                          int width, int height, int step)
{
    if (!active || livery < 0 || livery >= COUNT || picture == NULL || width <= 0 || height <= 0 || step < 1) {
        return;
    }
    if (choices[livery].design >= 0 && scene == 0) { /* the mask says which group every pixel of the paint belongs to */
        design_drawn(livery, 0, picture, mask, x, y, width, height, width, step, 1);
        return;
    }
    paint_drawn((unsigned char *)framebuffer, x, y, width * step, height * step, livery_context(livery, scene), picture,
                width, mask, step, 1);
}

void livery_get_all(unsigned char *colours)
{
    int livery, group, channel, at = 0;

    if (colours == NULL) {
        return;
    }
    for (livery = 0; livery < COUNT; livery++) {
        colours[at++] = (unsigned char)(choices[livery].design + 1);
        for (group = 0; group < GROUPS; group++) {
            const unsigned char *target = choices[livery].design < 0 ? models[livery].target[group]
                                                                     : choices[livery].target[group];
            for (channel = 0; channel < 3; channel++) {
                colours[at++] = target[channel];
            }
        }
    }
}

void livery_set_all(const unsigned char *colours)
{
    int livery, group, channel, at = 0;

    if (!active || colours == NULL) {
        return;
    }
    for (livery = 0; livery < COUNT; livery++) {
        int design = (int)colours[at++] - 1;

        if (design < 0 || design >= LIVERY_DESIGNS) {
            design = -1;
        }
        choices[livery].design = design;
        for (group = 0; group < GROUPS; group++) {
            unsigned char *target = design < 0 ? models[livery].target[group] : choices[livery].target[group];
            for (channel = 0; channel < 3; channel++) {
                target[channel] = colours[at++];
            }
        }
        refresh(livery);
    }
}

/* What a picture is that draw_picture has drawn: its family, its livery and where its paint is. */
static enum livery_family find_picture(const unsigned char *source, int width, int height, int *livery,
                                       const unsigned char **mask, int *which, int *heading_out)
{
    unsigned long offset = (unsigned long)source - (unsigned long)car_pictures;
    int file = -1, index, heading;

    *livery = -1;
    *mask = NULL;
    *which = -1;
    *heading_out = 0;
    if (width == SPRITE_SIZE && height == SPRITE_SIZE) {
        if (offset < SPRITE_FILE) {
            file = 0;
        }
        else if (offset >= SECOND_SPRITE_FILE && offset < SECOND_SPRITE_FILE + SPRITE_FILE) {
            file = 1;
            offset -= SECOND_SPRITE_FILE;
        }
        if (file >= 0 && offset % SPRITE_BYTES == 0 && offset / SPRITE_BYTES < COUNT * HEADINGS) {
            index = (int)(offset / SPRITE_BYTES);
            *livery = index / HEADINGS;
            heading = index % HEADINGS;
            *mask = mask_sprite[file][*livery] + heading * SPRITE_BYTES;
            *which = file == 0 ? MAP_SPRITE_A : MAP_SPRITE_B;
            *heading_out = heading;
            return file == 0 ? LIVERY_FAMILY_SPRITE_A : LIVERY_FAMILY_SPRITE_B;
        }
        for (file = 0; file < 2; file++) { /* a copy of the sprites somewhere else */
            for (index = 0; index < COUNT * HEADINGS; index++) {
                if (memcmp(source, sprites[file] + index * SPRITE_BYTES, SPRITE_BYTES) == 0) {
                    *livery = index / HEADINGS;
                    *mask = mask_sprite[file][*livery] + (index % HEADINGS) * SPRITE_BYTES;
                    *which = file == 0 ? MAP_SPRITE_A : MAP_SPRITE_B;
                    *heading_out = index % HEADINGS;
                    return file == 0 ? LIVERY_FAMILY_SPRITE_A : LIVERY_FAMILY_SPRITE_B;
                }
            }
        }
    }
    else if (width == SIDE_WIDTH && height == SIDE_HEIGHT) {
        for (index = 0; index < COUNT; index++) {
            if (memcmp(source, sides[index], SIDE_WIDTH * SIDE_HEIGHT) == 0) {
                *livery = index;
                *mask = mask_side[index];
                *which = MAP_SIDE;
                return LIVERY_FAMILY_SIDE;
            }
        }
    }
    else if (width == FRONT_SIZE && height == FRONT_SIZE) {
        for (index = 0; index < COUNT; index++) {
            if (memcmp(source, fronts[index], FRONT_SIZE * FRONT_SIZE) == 0) {
                *livery = index;
                *mask = mask_front;
                *which = MAP_FRONT;
                return LIVERY_FAMILY_FRONT;
            }
        }
    }
    return LIVERY_FAMILY_NONE;
}

void livery_drawn(const unsigned char *source, int x, int y, int width, int height)
{
    enum livery_family family;
    const unsigned char *mask;
    int livery, which, heading;

    if (!active) {
        return;
    }
    family = find_picture(source, width, height, &livery, &mask, &which, &heading);
    if (family != LIVERY_FAMILY_NONE && choices[livery].design >= 0 && which >= 0) {
        design_drawn(livery, family >= LIVERY_FAMILY_FRONT, source, design_map(choices[livery].design, which, heading,
                                                                             livery),
                     x, y, width, height, width, 1, 1);
        return;
    }
    paint_drawn((unsigned char *)framebuffer, x, y, width, height,
                family == LIVERY_FAMILY_NONE ? 0 : livery_context(livery, family >= LIVERY_FAMILY_FRONT), source, width,
                mask, 1, 1);
}

static int upper(int letter)
{
    return letter >= 'a' && letter <= 'z' ? letter - 32 : letter;
}

static int starts_with(const char *text, const char *prefix)
{
    while (*prefix != 0) {
        if (upper((unsigned char)*text) != upper((unsigned char)*prefix)) {
            return 0;
        }
        text++;
        prefix++;
    }
    return 1;
}

/* The livery of a file name such as carovr10.pcx or 13AA.pcx: -1 when the name says none. */
static int name_livery(const char *stem)
{
    int value = 0, digits = 0;

    while (*stem >= '0' && *stem <= '9' && digits < 2) {
        value = value * 10 + (*stem++ - '0');
        digits++;
    }
    if (digits > 0) {
        return *stem == 0 && value < COUNT ? value : -1;
    }
    if (upper((unsigned char)stem[0]) >= 'A' && upper((unsigned char)stem[0]) <= 'A' + COUNT - 1 && stem[1] == 0) {
        return upper((unsigned char)stem[0]) - 'A';
    }
    return -1;
}

/* What a file is that load_page_picture has drawn. A scene gets its mask when it is first drawn. */
static enum livery_family find_page(const char *name, int width, int *livery, const unsigned char **mask,
                                    int *which)
{
    const char *base = name, *dot, *c;
    char stem[32];
    int length = 0, k, number, mask_width = 0;
    enum livery_family family = LIVERY_FAMILY_NONE;
    unsigned char *family_mask = NULL;

    for (c = name; *c != 0; c++) {
        if (*c == '\\' || *c == '/' || *c == ':') {
            base = c + 1;
        }
    }
    for (dot = base; *dot != 0 && *dot != '.'; dot++) {
        ;
    }
    if (dot - base >= (int)sizeof(stem)) {
        return LIVERY_FAMILY_NONE;
    }
    while (base < dot) {
        stem[length++] = (char)upper((unsigned char)*base++);
    }
    stem[length] = 0;

    *livery = -1;
    *mask = NULL;
    *which = -1;
    if (starts_with(stem, "CAROVR") && (number = name_livery(stem + 6)) >= 0) {
        family = LIVERY_FAMILY_TOP;
        family_mask = mask_top;
        mask_width = TOP_WIDTH;
        *livery = number;
        *which = MAP_TOP;
    }
    else if (starts_with(stem, "SCARS") && (number = name_livery(stem + 5)) >= 0) {
        family = LIVERY_FAMILY_SCARS;
        family_mask = mask_scars;
        mask_width = SCARS_WIDTH;
        *livery = number;
        *which = MAP_SCARS;
    }
    else if (starts_with(stem, "SUITCL") && (number = name_livery(stem + 6)) >= 0) {
        family = LIVERY_FAMILY_SUIT;
        family_mask = mask_suit;
        mask_width = SUIT_WIDTH;
        *livery = number;
        *which = MAP_SUIT;
    }
    else {
        for (k = 0; k < SCENES; k++) {
            struct scene *s = &scenes[k];
            const char *rest = starts_with(stem, s->prefix) ? stem + strlen(s->prefix) : NULL;
            if (rest == NULL) {
                continue;
            }
            if (s->letters == 2) { /* two letters, the same */
                int letter = upper((unsigned char)rest[0]);
                if (letter == upper((unsigned char)rest[1]) && rest[2] == 0 && letter >= 'A' && letter <= 'A' + COUNT - 1) {
                    family = s->family;
                    *livery = letter - 'A';
                }
            }
            else if ((number = name_livery(rest)) >= 0) {
                family = s->family;
                *livery = number;
            }
            if (family != LIVERY_FAMILY_NONE) {
                if (!s->tried) {
                    build_scene(s);
                }
                family_mask = s->mask;
                mask_width = s->width;
                break;
            }
        }
    }
    if (family_mask != NULL && mask_width == width) { /* a picture of another size is not the one the mask was made for */
        *mask = family_mask;
        return family;
    }
    return LIVERY_FAMILY_NONE;
}

static void livery_page_pixels_drawn(const char *name, const unsigned char *pixels, int x, int y, int width,
                                     int height, unsigned int flags)
{
    enum livery_family family;
    const unsigned char *mask;
    int livery, which, left = 0, top = 0, right = width, bottom = height, clip = (flags & 0x200) != 0;

    family = find_page(name, width, &livery, &mask, &which);
    if (clip) { /* unpack_pcx writes only what lies in picture_area, and never a zero */
        if (picture_area[0] > x) {
            left = picture_area[0] - x;
        }
        if (picture_area[0] + picture_area[2] < x + width - 1) {
            right = picture_area[0] + picture_area[2] - x + 1;
        }
        if (picture_area[1] > 0) {
            top = picture_area[1];
        }
        if (picture_area[1] + picture_area[3] < height - 1) {
            bottom = picture_area[1] + picture_area[3] + 1;
        }
        if (left < 0) {
            left = 0;
        }
        if (top < 0) {
            top = 0;
        }
        if (right > width) {
            right = width;
        }
        if (bottom > height) {
            bottom = height;
        }
    }
    if (right <= left || bottom <= top) {
        return;
    }
    if (family != LIVERY_FAMILY_NONE && choices[livery].design >= 0 && which >= 0) {
        /* a design: every group marks its own pixels of the picture */
        const unsigned char *map = design_map(choices[livery].design, which, 0, livery);

        design_drawn(livery, 0, pixels + top * width + left, map != NULL ? map + top * width + left : NULL, x + left,
                     y + top, right - left, bottom - top, width, 1, clip || (flags & 0x20) != 0);
        return;
    }
    paint_drawn((unsigned char *)framebuffer, x + left, y + top, right - left, bottom - top,
                family == LIVERY_FAMILY_NONE ? 0 : livery_context(livery, family >= LIVERY_FAMILY_FRONT),
                pixels + top * width + left, width, mask != NULL ? mask + top * width + left : NULL, 1,
                clip || (flags & 0x20) != 0);
}

void livery_page_drawn(const char *name, const unsigned char *data, int size, int x, int y, int width, int height,
                       unsigned int flags)
{
    if (!active || width <= 0 || height <= 0 || width * height > MOST) {
        return;
    }
    if (!decode_rows(decoded, width, height, data, size)) {
        paint_clear((unsigned char *)framebuffer, x, y, width, height);
        return;
    }
    livery_page_pixels_drawn(name, decoded, x, y, width, height, flags);
}

/* load_page_picture has drawn pixels of width by height palette indices (0 is see-through) at (x, y). */
void livery_page_pixels(const char *name, const unsigned char *pixels, int x, int y, int width, int height,
                        unsigned int flags)
{
    if (!active || pixels == NULL || width <= 0 || height <= 0 || width * height > MOST) {
        return;
    }
    livery_page_pixels_drawn(name, pixels, x, y, width, height, flags);
}

/* The movies of the race messages: flis\pitsApal.fli and the like for one car, flis\abpal.fli for two. A movie of one
 * car comes in 13 files, one for each livery, and a movie of two cars in 169, one for each pair of liveries. All
 * the files of a kind of movie have the same palette, and that palette is not the one of the car pictures. So the
 * paint of a movie is found as in a scene: where the colours of the liveries are far apart, with the palette of the
 * movie. livery.c therefore decodes the movie of the player and, beside it, the movies that show the same frame
 * with another livery on a car, and marks the pixels that are far apart in colour. The colour of a pixel of paint
 * is what the palette of the movie has for the byte of the pixel.
 *
 * The decoder follows draw_movie_frame, draw_movie_runs and draw_movie_line_changes of the game. They read the
 * files that the game comes with, which are not the FLI format as it is described: in a run of bytes a count above
 * 0 is that many pixels of one byte and a count below 0 as many bytes as it says, and a picture has rows of 320
 * bytes. What the decoder makes of the movie of the player is compared with what the game drew: a frame that is
 * not the same is left as the game drew it. A movie that is not one of these, or that shows no livery of the
 * player, is not opened at all. */

#define MOVIE_FLI 0xaf11
#define MOVIE_FLC 0xaf12
#define MOVIE_WIDTH 320
#define MOVIE_HEIGHT 200
#define MOVIE_PIXELS (MOVIE_WIDTH * MOVIE_HEIGHT)
#define MOVIE_MOST (1 + 2 * (COUNT - 1))
#define MOVIE_LARGEST (4 * 1024 * 1024)

struct movie {
    unsigned char *file;
    long size;
    long first, at; /* where its frames begin, and where the next one lies; -1 when there is none */
    unsigned char *pixels;
    int car; /* the car whose paint it tells from the movie of the player; -1 for that movie */
};

static struct {
    struct movie movies[MOVIE_MOST];
    int count;
    int cars;
    int livery[2];
    int context[2];
    int frame;         /* the frame that is shown, 0 for none */
    int shift;         /* how far the colours of the palette were moved to the left */
    unsigned char palette[768];
    unsigned char *mask[2]; /* the paint of each car in the frame that is shown */
    int *queue;
    unsigned char *owners; /* the context of every pixel of the frame that is shown */
    unsigned char *bits;   /* the picture of the game that it is shown in */
    int watched;
} film;

static unsigned int movie_long(const unsigned char *at)
{
    return (unsigned int)at[0] | ((unsigned int)at[1] << 8) | ((unsigned int)at[2] << 16) | ((unsigned int)at[3] << 24);
}

static int movie_short(const unsigned char *at)
{
    return at[0] | (at[1] << 8);
}

/* Reads a whole movie of the game. 0 when there is no such file, or it is not a movie of 320 by 200 pixels. */
static int movie_load(struct movie *m, const char *name)
{
    FILE *file = open_game_file(name);
    long size = 0;
    unsigned int type = 0;

    m->file = NULL;
    m->pixels = NULL;
    m->car = -1;
    if (file == NULL) {
        return 0;
    }
    if (fseek(file, 0, SEEK_END) == 0 && (size = ftell(file)) > 128 && size <= MOVIE_LARGEST
        && fseek(file, 0, SEEK_SET) == 0 && (m->file = pixels((int)size)) != NULL
        && (m->pixels = pixels(MOVIE_PIXELS)) != NULL && fread(m->file, 1, (size_t)size, file) == (size_t)size) {
        type = (unsigned int)movie_short(m->file + 4);
        m->size = size;
        m->first = type == MOVIE_FLI ? 0x80 : (long)movie_long(m->file + 0x50);
        m->at = m->first;
        if ((type != MOVIE_FLI && type != MOVIE_FLC) || movie_short(m->file + 8) != MOVIE_WIDTH
            || movie_short(m->file + 10) != MOVIE_HEIGHT || movie_short(m->file + 12) != 8 || m->first < 0x80
            || m->first >= size) {
            free(m->file);
            free(m->pixels);
            m->file = m->pixels = NULL;
        }
    }
    else {
        free(m->file);
        free(m->pixels);
        m->file = m->pixels = NULL;
    }
    fclose(file);
    return m->file != NULL;
}

/* The pixels of a run, as repeat_movie_pixel and copy_movie_pixels write them. What lies beside the picture is not
 * written, which the game does. */
static void movie_repeat(unsigned char *pixels, int x, int y, int byte, int count)
{
    int i;

    if (y < 0 || y >= MOVIE_HEIGHT) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (x + i >= 0 && x + i < MOVIE_WIDTH) {
            pixels[y * MOVIE_WIDTH + x + i] = (unsigned char)byte;
        }
    }
}

static void movie_copy(unsigned char *pixels, int x, int y, const unsigned char *from, int count)
{
    int i;

    if (y < 0 || y >= MOVIE_HEIGHT) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (x + i >= 0 && x + i < MOVIE_WIDTH) {
            pixels[y * MOVIE_WIDTH + x + i] = from[i];
        }
    }
}

/* A frame of runs of bytes, as draw_movie_runs draws it. 0 when the data ends before the picture does. */
static int movie_runs(unsigned char *pixels, const unsigned char *data, long size)
{
    long at = 0;
    int y, x, count;

    for (y = 0; y < MOVIE_HEIGHT; y++) {
        x = 0;
        at++; /* the number of packets of the row, which the game passes over */
        count = 0;
        while (x + count < MOVIE_WIDTH) {
            x += count;
            if (at >= size) {
                return 0;
            }
            count = (signed char)data[at++];
            if (count >= 0) {
                if (at >= size) {
                    return 0;
                }
                movie_repeat(pixels, x, y, data[at++], count);
            }
            else {
                count = -count;
                if (count > size - at) {
                    return 0;
                }
                movie_copy(pixels, x, y, data + at, count);
                at += count;
            }
        }
    }
    return 1;
}

/* The lines of a frame that changed, as draw_movie_line_changes draws them. 0 when the data ends before they do. */
static int movie_lines(unsigned char *pixels, const unsigned char *data, long size)
{
    long at = 4;
    int y, lines, x = 0;

    if (size < 4) {
        return 0;
    }
    y = movie_short(data);
    lines = movie_short(data + 2);
    while (--lines >= 0 && x < 0x280) {
        int packets;

        x = 0;
        if (at >= size) {
            return 0;
        }
        packets = data[at++];
        while (packets > 0 && x < 0x280) {
            int count;

            if (size - at < 2) {
                return 0;
            }
            x += data[at++];
            count = (signed char)data[at++];
            if (count < 0) {
                count = -count;
                if (at >= size) {
                    return 0;
                }
                movie_repeat(pixels, x, y, data[at++], count);
            }
            else {
                if (count > size - at) {
                    return 0;
                }
                movie_copy(pixels, x, y, data + at, count);
                at += count;
            }
            x += count;
            packets--;
        }
        y++;
    }
    return 1;
}

/* The colours of a palette, as read_movie_palette reads them: red, green and blue of every colour. */
static int movie_colours(const unsigned char *data, long size, int shift, unsigned char *out)
{
    long at = 2;
    int blocks, index = 0;

    if (size < 2) {
        return 0;
    }
    blocks = movie_short(data);
    while (--blocks >= 0) {
        int run, j;

        if (size - at < 2) {
            return 0;
        }
        index += data[at++];
        run = data[at++];
        if (run == 0) {
            run = 0x100;
        }
        if ((long)run * 3 > size - at) {
            return 0;
        }
        for (j = 0; j < run; j++) {
            if (index < 256) {
                out[index * 3] = (unsigned char)(data[at] << shift);
                out[index * 3 + 1] = (unsigned char)(data[at + 1] << shift);
                out[index * 3 + 2] = (unsigned char)(data[at + 2] << shift);
            }
            at += 3;
            index++;
        }
    }
    return 1;
}

/* The next frame of a movie, as draw_movie_frame draws it. 0 when there is none, or it is not one that can be
 * drawn: a chunk of kind 7, which no movie of the game has, is passed over as the game passes over the kinds that
 * it does not know, and would make the frame of the player unlike what the game drew. */
static int movie_next(struct movie *m, unsigned char *palette, int *shift)
{
    const unsigned char *frame, *chunk;
    long size, chunk_size, left;
    int i, chunks;

    if (m->at < 0 || m->size - m->at < 16) {
        return 0;
    }
    frame = m->file + m->at;
    size = (long)movie_long(frame);
    if (movie_short(frame + 4) != 0xf1fa || size < 16 || size > m->size - m->at) {
        return 0;
    }
    m->at += size;
    chunks = movie_short(frame + 6);
    chunk = frame + 16;
    for (i = 0; i < chunks; i++) {
        int kind;

        if (size - (long)(chunk - frame) < 6) {
            return 0;
        }
        chunk_size = (long)movie_long(chunk);
        kind = (int)(unsigned short)movie_long(chunk + 4);
        if (chunk_size < 6 || chunk_size > size - (long)(chunk - frame)) {
            return 0;
        }
        left = chunk_size - 6;
        switch (kind) {
        case 0xf:
            if (!movie_runs(m->pixels, chunk + 6, left)) {
                return 0;
            }
            break;
        case 0xc:
            if (!movie_lines(m->pixels, chunk + 6, left)) {
                return 0;
            }
            break;
        case 4:
        case 0xb:
            if (palette != NULL && !movie_colours(chunk + 6, left, kind == 4 ? 0 : 2, palette)) {
                return 0;
            }
            if (shift != NULL) {
                *shift = kind == 4 ? 0 : 2;
            }
            break;
        case 0xd:
            memset(m->pixels, 0x0a, MOVIE_PIXELS);
            break;
        case 0x10:
            if (left < MOVIE_PIXELS) {
                return 0;
            }
            memcpy(m->pixels, chunk + 6, MOVIE_PIXELS);
            break;
        default:
            break;
        }
        chunk += chunk_size;
    }
    return 1;
}

/* The cars of a movie of a race message, from its name: flis\pitsApal.fli has one car, flis\abpal.fli two. Returns
 * how many there are, 0 when the name is not that of such a movie; livery has the livery of each car, and at where
 * the letter of the car stands in the name. */
static int movie_name(const char *name, int *livery, int *at)
{
    const char *base = name, *dot, *c;
    char stem[24];
    int start, length = 0, rest, car, letter;

    for (c = name; *c != 0; c++) {
        if (*c == '\\' || *c == '/' || *c == ':') {
            base = c + 1;
        }
    }
    for (dot = base; *dot != 0 && *dot != '.'; dot++) {
        ;
    }
    if (*dot == 0 || dot - base >= (int)sizeof(stem) || !starts_with(dot + 1, "FLI")) {
        return 0;
    }
    start = (int)(base - name);
    while (base < dot) {
        stem[length++] = (char)upper((unsigned char)*base++);
    }
    stem[length] = 0;
    rest = length - 3;
    if (rest < 2 || !starts_with(stem + rest, "PAL")) {
        return 0;
    }
    for (car = 0; car < (rest == 2 ? 2 : 1); car++) {
        letter = upper((unsigned char)stem[rest == 2 ? car : rest - 1]) - 'A';
        if (letter < 0 || letter >= COUNT) {
            return 0;
        }
        livery[car] = letter;
        at[car] = start + (rest == 2 ? car : rest - 1);
    }
    return rest == 2 ? 2 : 1;
}

/* The colour of 1996 that stands for a group, as the palette of a movie has it: a movie keeps 6 bits of a colour. */
static void movie_reference(int index, unsigned char *out)
{
    int channel;

    for (channel = 0; channel < 3; channel++) {
        out[channel] = (unsigned char)(film.shift == 2 ? palette[index][channel] & 0xfc : palette[index][channel]);
    }
}

/* The colours that a movie shows a livery in. Every colour of its palette belongs to the group whose colour of
 * 1996 is nearest, and is shown as bright or as dark as it was beside that colour. */
static void movie_table(int livery, unsigned int *out)
{
    const struct model *m = &models[livery];
    int index, g;

    for (index = 0; index < 256; index++) {
        const unsigned char *rgb = film.palette + index * 3;
        struct described colour, reference;
        unsigned char was[3];
        int group = -1;
        double nearest = 0.0;

        out[index] = paint_colour(rgb[0], rgb[1], rgb[2]);
        describe(rgb, &colour);
        for (g = 0; g < m->group_count; g++) {
            double distance;

            movie_reference(m->groups[g].colour, was);
            describe(was, &reference);
            distance = nearness(&colour, &reference);
            if (group < 0 || distance < nearest) {
                group = g;
                nearest = distance;
            }
        }
        if (group >= 0) {
            const unsigned char *target = m->target[group];
            int design = choices[livery].design;

            if (design >= 0) { /* a design takes the group of 1996 for one of its own */
                const struct livery_design *d = &livery_designs[design];
                target = choices[livery].target[d->scene[group] < d->groups ? d->scene[group] : 0];
            }
            if (design >= 0 || memcmp(target, palette[m->groups[group].colour], 3) != 0) {
                unsigned char shown[3];

                movie_reference(m->groups[group].colour, was);
                recolour(rgb, was, target, &m->groups[group], shown);
                out[index] = paint_colour(shown[0], shown[1], shown[2]);
            }
        }
    }
}

/* Brings the contexts of the movie in line with its palette. */
static void movie_refresh(void)
{
    int car;

    for (car = 0; car < film.cars; car++) {
        if (livery_is_custom(film.livery[car]) && (car == 0 || film.livery[car] != film.livery[0])) {
            unsigned int colours[256];

            movie_table(film.livery[car], colours);
            if (film.context[car] == 0) {
                film.context[car] = paint_context_open(colours);
            }
            else {
                paint_context_set(film.context[car], colours);
            }
        }
    }
}

void livery_movie_start(const char *name)
{
    char path[PATH];
    int livery[2], at[2], cars, car, other, index, custom = 0, same;

    livery_movie_stop();
    if (!active || name == NULL || (cars = movie_name(name, livery, at)) == 0) {
        return;
    }
    for (car = 0; car < cars; car++) {
        custom |= livery_is_custom(livery[car]);
    }
    if (!custom) {
        return;
    }
    film.cars = cars;
    film.livery[0] = livery[0];
    film.livery[1] = cars == 2 ? livery[1] : livery[0];
    same = cars == 2 && livery[0] == livery[1];
    if (!movie_load(&film.movies[0], name)) {
        return;
    }
    film.count = 1;
    for (car = 0; car < cars; car++) {
        if (!livery_is_custom(livery[car]) || (car == 1 && livery[0] == livery[1])) {
            continue; /* with one livery on both cars, the movies of that livery on both cars are beside it */
        }
        for (other = 0; other < COUNT; other++) {
            if (other == livery[car]) {
                continue;
            }
            for (index = 0; name[index] != 0 && index < (int)sizeof(path) - 1; index++) {
                path[index] = name[index];
            }
            path[index] = 0;
            path[at[car]] = (char)('A' + other);
            if (same) {
                path[at[1]] = (char)('A' + other); /* both cars change with the livery, so both are told apart */
            }
            if (movie_load(&film.movies[film.count], path)) {
                film.movies[film.count].car = car;
                film.count++;
            }
        }
    }
    film.owners = pixels(MOVIE_PIXELS);
    film.mask[0] = pixels(MOVIE_PIXELS);
    film.mask[1] = cars == 2 ? pixels(MOVIE_PIXELS) : NULL;
    film.queue = (int *)malloc(sizeof(int) * MOVIE_PIXELS);
    if (film.owners == NULL || film.mask[0] == NULL || (cars == 2 && film.mask[1] == NULL) || film.queue == NULL) {
        livery_movie_stop();
    }
}

void livery_movie_frame(int frame, unsigned char *pixels, int width, int height)
{
    unsigned char before[768];
    int k, at, car;

    if (film.count == 0 || frame < 1 || pixels == NULL || width != MOVIE_WIDTH || height != MOVIE_HEIGHT) {
        return;
    }
    if (frame != film.frame + 1) { /* the movie begins again */
        for (k = 0; k < film.count; k++) {
            film.movies[k].at = film.movies[k].first;
            memset(film.movies[k].pixels, 0, MOVIE_PIXELS);
        }
        film.frame = 0;
    }
    memcpy(before, film.palette, sizeof(before));
    while (film.frame < frame) {
        film.frame++;
        if (!movie_next(&film.movies[0], film.palette, &film.shift)
            || memcmp(film.movies[0].pixels, pixels, MOVIE_PIXELS) != 0) {
            livery_movie_stop(); /* the game drew something else: it is left as the game drew it */
            return;
        }
        for (k = 1; k < film.count; k++) {
            if (film.movies[k].at >= 0 && !movie_next(&film.movies[k], NULL, NULL)) {
                film.movies[k].at = -1; /* it has no frame to compare with, from here on */
            }
        }
    }
    if (memcmp(before, film.palette, sizeof(before)) != 0) {
        movie_refresh();
    }
    memset(film.owners, 0, MOVIE_PIXELS);
    for (car = 0; car < film.cars; car++) {
        unsigned char *pictures[MOVIE_MOST];
        int context = film.context[car], count = 0;

        if (context == 0) {
            continue; /* the livery of this car is not one of the player's own */
        }
        pictures[count++] = film.movies[0].pixels;
        for (k = 1; k < film.count; k++) {
            if (film.movies[k].car == car && film.movies[k].at >= 0) {
                pictures[count++] = film.movies[k].pixels;
            }
        }
        spread_mask(pictures, count, width, height, film.palette, film.mask[car], film.queue);
        for (at = 0; at < MOVIE_PIXELS; at++) {
            if (film.mask[car][at] && film.owners[at] == 0) {
                film.owners[at] = (unsigned char)context;
            }
        }
    }
    if (!film.watched) {
        paint_open_size(pixels, width, height);
        film.watched = 1;
    }
    film.bits = pixels;
    paint_drawn_by(pixels, 0, 0, width, height, film.owners, pixels, width);
}

void livery_movie_repaint(unsigned char *pixels, int width, int height)
{
    if (film.count > 0 && film.frame > 0 && pixels == film.bits && width == MOVIE_WIDTH && height == MOVIE_HEIGHT) {
        paint_drawn_by(pixels, 0, 0, width, height, film.owners, pixels, width);
    }
}

void livery_movie_stop(void)
{
    int k, car;

    for (k = 0; k < film.count; k++) {
        free(film.movies[k].file);
        free(film.movies[k].pixels);
    }
    for (car = 0; car < 2; car++) {
        if (film.context[car] != 0) {
            paint_context_close(film.context[car]);
        }
        free(film.mask[car]);
    }
    free(film.queue);
    if (film.watched) {
        paint_close(film.bits);
    }
    free(film.owners);
    memset(&film, 0, sizeof(film));
}
int livery_write(FILE *file, int only, const char *name)
{
    int livery, group, written = 0;

    if (file == NULL || !active) {
        return 0;
    }
    fprintf(file, "gpm2x-livery 1\n");
    if (name != NULL && name[0] != 0) {
        fprintf(file, "name %s\n", name);
    }
    for (livery = 0; livery < COUNT; livery++) {
        int groups = layout_groups(livery);

        if (only >= 0 ? livery != only : !livery_is_custom(livery)) {
            continue;
        }
        fprintf(file, "livery %d\n", livery);
        if (choices[livery].design >= 0) {
            fprintf(file, "design %d\n", choices[livery].design);
        }
        for (group = 0; group < groups; group++) {
            const unsigned char *from = choices[livery].design < 0 ? palette[models[livery].groups[group].colour]
                                                                  : livery_designs[choices[livery].design].colour[group];
            const unsigned char *to = choices[livery].design < 0 ? models[livery].target[group]
                                                                : choices[livery].target[group];
            if (memcmp(from, to, 3) != 0) {
                fprintf(file, "colour %d,%d,%d %d,%d,%d\n", from[0], from[1], from[2], to[0], to[1], to[2]);
            }
        }
        written++;
    }
    return written;
}

int livery_read(FILE *file, int first, int *layout)
{
    char line[256];
    int current = -1, sections = 0, chosen = -1, k;

    if (layout != NULL) {
        *layout = -1;
    }
    if (file == NULL || !active) {
        return 0;
    }
    if (fgets(line, sizeof(line), file) == NULL || strncmp(line, "gpm2x-livery 1", 14) != 0) {
        return 0;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        int number, from[3], to[3];
        if (sscanf(line, "livery %d", &number) == 1) {
            current = -1;
            if (number < 0 || number >= COUNT || (first && sections > 0)) {
                continue;
            }
            if (!first && sections == 0) {
                /* The other layouts go back to 1996 when the first livery of the file is found: a file that holds
                 * none leaves the liveries of the player alone. */
                for (k = 0; k < COUNT; k++) {
                    choices[k].design = -1;
                    reset_targets(k);
                }
            }
            current = number;
            if (sections == 0) {
                chosen = number;
            }
            choices[current].design = -1;
            reset_targets(current);
            sections++;
        }
        else if (current >= 0 && sscanf(line, "design %d", &number) == 1) {
            if (number >= 0 && number < LIVERY_DESIGNS) {
                choices[current].design = number;
                for (k = 0; k < GROUPS; k++) {
                    memcpy(choices[current].target[k], livery_designs[number].colour[k], 3);
                }
            }
            else {
                /* A design that is not one of them: the rest of this livery is not taken, and it stays as of 1996. */
                choices[current].design = -1;
                reset_targets(current);
                current = -1;
            }
        }
        else if (current >= 0
                 && sscanf(line, "colour %d,%d,%d %d,%d,%d", &from[0], &from[1], &from[2], &to[0], &to[1], &to[2]) == 6) {
            unsigned char source[3], target[3];
            for (k = 0; k < 3; k++) {
                source[k] = (unsigned char)(from[k] < 0 ? 0 : from[k] > 255 ? 255 : from[k]);
                target[k] = (unsigned char)(to[k] < 0 ? 0 : to[k] > 255 ? 255 : to[k]);
            }
            set_from_pair(current, source, target);
        }
    }
    if (sections > 0) {
        if (first) {
            refresh(chosen);
        }
        else {
            for (k = 0; k < COUNT; k++) {
                refresh(k);
            }
        }
    }
    if (layout != NULL) {
        *layout = chosen; /* the livery of the file, which carries its design with it */
    }
    return sections > 0;
}

static void sidecar_name(const char *save_name, char *out, size_t size)
{
    const char *dot = strrchr(save_name, '.');
    const char *slash = strrchr(save_name, '\\');
    const char *forward = strrchr(save_name, '/');

    if (forward != NULL && (slash == NULL || forward > slash)) {
        slash = forward;
    }
    if (dot != NULL && (slash == NULL || dot > slash)) {
        snprintf(out, size, "%.*s.liv", (int)(dot - save_name), save_name);
    }
    else {
        snprintf(out, size, "%s.liv", save_name);
    }
}

void livery_sidecar_save(const char *save_name)
{
    char name[PATH];
    FILE *file;

    if (!option(OPTION_LIVERY_EDITOR) || !active || save_name == NULL || save_name[0] == 0) {
        return;
    }
    sidecar_name(save_name, name, sizeof(name));
    if (livery_custom_count() == 0) {
        remove(name); /* the saved game has the liveries of 1996 */
        return;
    }
    if ((file = fopen(name, "w")) != NULL) {
        livery_write(file, -1, NULL);
        fclose(file);
    }
}

void livery_sidecar_load(const char *save_name)
{
    char name[PATH];
    FILE *file;

    if (!option(OPTION_LIVERY_EDITOR) || save_name == NULL || save_name[0] == 0) {
        return;
    }
    sidecar_name(save_name, name, sizeof(name));
    if ((file = fopen(name, "r")) == NULL) {
        livery_reset_all(); /* a saved game without liveries of its own */
        return;
    }
    if (livery_open() && !livery_read(file, 0, NULL)) {
        livery_reset_all(); /* a saved game whose file beside it holds no livery */
    }
    fclose(file);
}