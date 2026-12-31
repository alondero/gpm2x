/* Common-format images (PNG, JPEG, BMP, TGA, GIF) in the folders of the game. docs/IMAGES.md describes the
 * folders and the palette rules. stb_image.h (public domain / MIT, third_party/) does the decoding.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "image.h"
#include "mods.h"

#define STBI_NO_STDIO
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_ONLY_BMP
#define STBI_ONLY_TGA
#define STBI_ONLY_GIF
#define STB_IMAGE_IMPLEMENTATION
#ifdef _MSC_VER
#pragma warning(push, 0)
#endif
#include "../../third_party/stb_image.h"
#ifdef _MSC_VER
#pragma warning(pop)
#endif

static const char *const common_extensions[] = {".png", ".jpg", ".jpeg", ".bmp", ".tga", ".gif"};
#define COMMON_EXTENSIONS ((int)(sizeof(common_extensions) / sizeof(common_extensions[0])))

static unsigned char current_palette[768];
static int current_palette_valid;

static int lower_letter(int c)
{
    return c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c;
}

static int same_name(const char *a, const char *b)
{
    while (*a && *b) {
        if (lower_letter((unsigned char)*a) != lower_letter((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}

static int is_separator(int c)
{
    return c == '\\' || c == '/';
}

static int is_absolute_name(const char *name)
{
    return name[0] == '\\' || name[0] == '/' || (isalpha((unsigned char)name[0]) && name[1] == ':');
}

static int has_parent_path(const char *name)
{
    return strstr(name, "..") != NULL;
}

static int path_exists(const char *path)
{
    DWORD attributes = GetFileAttributesA(path);

    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

static void copy_path(char *to, int size, const char *from)
{
    if (size <= 0) {
        return;
    }
    strncpy(to, from, (size_t)size - 1);
    to[size - 1] = 0;
}

static const char *last_extension(const char *name)
{
    const char *at, *separator = NULL, *dot = NULL;

    for (at = name; *at; at++) {
        if (is_separator(*at)) {
            separator = at;
            dot = NULL;
        } else if (*at == '.') {
            dot = at;
        }
    }
    if (dot != NULL && dot > (separator != NULL ? separator + 1 : name)) {
        return dot;
    }
    return NULL;
}

static void strip_extension(const char *name, char *stem, int size)
{
    const char *dot = last_extension(name);
    int length;

    if (dot == NULL) {
        copy_path(stem, size, name);
        return;
    }
    length = (int)(dot - name);
    if (length >= size) {
        length = size - 1;
    }
    if (length < 0) {
        length = 0;
    }
    memcpy(stem, name, (size_t)length);
    stem[length] = 0;
}

int image_is_common_name(const char *name)
{
    const char *dot;
    int i;

    if (name == NULL || (dot = last_extension(name)) == NULL) {
        return 0;
    }
    for (i = 0; i < COMMON_EXTENSIONS; i++) {
        if (same_name(dot, common_extensions[i])) {
            return 1;
        }
    }
    return 0;
}

static int find_alternate(const char *root, const char *stem, char *found, int size)
{
    char path[IMAGE_PATH_MAX];
    int i;

    for (i = 0; i < COMMON_EXTENSIONS; i++) {
        if (root != NULL && root[0] != 0) {
            if (snprintf(path, sizeof(path), "%s\\%s%s", root, stem, common_extensions[i]) >= (int)sizeof(path)) {
                continue;
            }
        } else if (snprintf(path, sizeof(path), "%s%s", stem, common_extensions[i]) >= (int)sizeof(path)) {
            continue;
        }
        if (path_exists(path)) {
            copy_path(found, size, path);
            return 1;
        }
    }
    return 0;
}

static int find_relative_block(const char *root, const char *stem, int block, char *found, int size)
{
    char base[IMAGE_PATH_MAX];

    if (snprintf(base, sizeof(base), "%s\\%d", stem, block) >= (int)sizeof(base)) {
        return 0;
    }
    return find_alternate(root, base, found, size);
}

int image_find_page(const char *name, char *found, int size)
{
    char stem[IMAGE_PATH_MAX];
    char path[IMAGE_PATH_MAX];
    int i, mods;

    if (name == NULL || name[0] == 0 || found == NULL || size <= 0) {
        return 0;
    }
    if (image_is_common_name(name) && path_exists(name)) {
        copy_path(found, size, name);
        return 1;
    }
    strip_extension(name, stem, sizeof(stem));
    if (is_absolute_name(name) || has_parent_path(name)) {
        return find_alternate(NULL, stem, found, size);
    }
    mods = mod_count();
    for (i = 0; i < mods; i++) {
        const char *folder = mod_folder(i);

        if (folder == NULL) {
            continue;
        }
        if (snprintf(path, sizeof(path), "%s\\images", folder) < (int)sizeof(path)
            && find_alternate(path, stem, found, size)) {
            return 1;
        }
        if (find_alternate(folder, stem, found, size)) {
            return 1;
        }
        if (snprintf(path, sizeof(path), "%s\\%s", folder, name) < (int)sizeof(path) && path_exists(path)) {
            return 2; /* this mod has the original file itself */
        }
    }
    if (find_alternate("images", stem, found, size)) {
        return 1;
    }
    return find_alternate(NULL, stem, found, size);
}

int image_find_block(const char *sheet, int block, char *found, int size)
{
    char stem[IMAGE_PATH_MAX];
    char path[IMAGE_PATH_MAX];
    int i, mods;

    if (sheet == NULL || sheet[0] == 0 || found == NULL || size <= 0 || block < 0) {
        return 0;
    }
    strip_extension(sheet, stem, sizeof(stem));
    if (is_absolute_name(sheet) || has_parent_path(sheet)) {
        return find_relative_block(NULL, stem, block, found, size);
    }
    mods = mod_count();
    for (i = 0; i < mods; i++) {
        const char *folder = mod_folder(i);

        if (folder == NULL) {
            continue;
        }
        if (snprintf(path, sizeof(path), "%s\\images", folder) < (int)sizeof(path)
            && find_relative_block(path, stem, block, found, size)) {
            return 1;
        }
        if (find_relative_block(folder, stem, block, found, size)) {
            return 1;
        }
        if (snprintf(path, sizeof(path), "%s\\%s", folder, sheet) < (int)sizeof(path) && path_exists(path)) {
            return 2; /* this mod has the sheet itself */
        }
    }
    if (find_relative_block("images", stem, block, found, size)) {
        return 1;
    }
    return find_relative_block(NULL, stem, block, found, size);
}

void image_set_palette(const unsigned char *rgb)
{
    int i, any = 0;

    if (rgb == NULL) {
        return;
    }
    memcpy(current_palette, rgb, sizeof(current_palette));
    for (i = 10; i <= 244; i++) {
        if (current_palette[i * 3] || current_palette[i * 3 + 1] || current_palette[i * 3 + 2]) {
            any = 1;
            break;
        }
    }
    current_palette_valid = any;
}

const unsigned char *image_current_palette(void)
{
    return current_palette;
}

static int palette_has_colours(const unsigned char *palette)
{
    int j;

    for (j = 10; j <= 244; j++) {
        if (palette[j * 3] || palette[j * 3 + 1] || palette[j * 3 + 2]) {
            return 1;
        }
    }
    return 0;
}

static int read_standard_palette(unsigned char *palette)
{
    static const char *const raw_candidates[] = {"gpm.pal", "GPM.PAL"};
    static const char *const pcx_candidates[] = {"dumgame.pcx", "DUMGAME.PCX", "main3.pcx", "MAIN3.PCX",
                                                "custom.pcx", "CUSTOM.PCX", "gpmtitle.pcx", "GPMTITLE.PCX"};
    int i;
    unsigned char bytes[768];

    for (i = 0; i < (int)(sizeof(raw_candidates) / sizeof(raw_candidates[0])); i++) {
        FILE *file = fopen(raw_candidates[i], "rb");
        long size;

        if (file == NULL) {
            continue;
        }
        if (fseek(file, 0, SEEK_END) == 0 && (size = ftell(file)) == 768 && fseek(file, 0, SEEK_SET) == 0
            && fread(bytes, 1, sizeof(bytes), file) == sizeof(bytes)) {
            fclose(file);
            if (palette_has_colours(bytes)) {
                memcpy(palette, bytes, 768);
                return 1;
            }
        } else {
            fclose(file);
        }
    }
    for (i = 0; i < (int)(sizeof(pcx_candidates) / sizeof(pcx_candidates[0])); i++) {
        FILE *file = fopen(pcx_candidates[i], "rb");
        long size;
        unsigned char header[128];

        if (file == NULL) {
            continue;
        }
        if (fseek(file, 0, SEEK_END) == 0 && (size = ftell(file)) >= 0x80 + 0x300 && fseek(file, 0, SEEK_SET) == 0
            && fread(header, 1, sizeof(header), file) == sizeof(header) && header[0] == 0x0a
            && fseek(file, size - 0x300, SEEK_SET) == 0 && fread(bytes, 1, sizeof(bytes), file) == sizeof(bytes)) {
            fclose(file);
            if (palette_has_colours(bytes)) {
                memcpy(palette, bytes, 768);
                return 1;
            }
        } else {
            fclose(file);
        }
    }
    return 0;
}

static void fallback_palette(unsigned char *palette)
{
    int r, g, b, at = 0;

    memset(palette, 0, 768);
    for (r = 0; r < 6 && at < 216; r++) {
        for (g = 0; g < 6 && at < 216; g++) {
            for (b = 0; b < 6 && at < 216; b++, at++) {
                int index = 10 + at;
                palette[index * 3] = (unsigned char)(r * 51);
                palette[index * 3 + 1] = (unsigned char)(g * 51);
                palette[index * 3 + 2] = (unsigned char)(b * 51);
            }
        }
    }
    palette[255 * 3] = palette[255 * 3 + 1] = palette[255 * 3 + 2] = 255;
}

static void fill_block_palette(unsigned char *palette)
{
    if (current_palette_valid) {
        memcpy(palette, current_palette, 768);
    } else if (read_standard_palette(palette)) {
        memcpy(current_palette, palette, 768);
        current_palette_valid = 1;
    } else {
        fallback_palette(palette);
    }
}

struct palette_target {
    int count;
    int red[236], green[236], blue[236], index[236];
};

static void target_add(struct palette_target *target, int red, int green, int blue, int index)
{
    if (target->count < 236) {
        int at = target->count++;
        target->red[at] = red;
        target->green[at] = green;
        target->blue[at] = blue;
        target->index[at] = index;
    }
}

static void target_from_palette(const unsigned char *palette, struct palette_target *target)
{
    int i;

    target->count = 0;
    for (i = 10; i <= 244; i++) {
        target_add(target, palette[i * 3], palette[i * 3 + 1], palette[i * 3 + 2], i);
    }
    target_add(target, 255, 255, 255, 255); /* entry 255 of the game is white */
}

static void target_from_adaptive(const unsigned char *palette, int count, struct palette_target *target)
{
    int i;

    target->count = 0;
    for (i = 0; i < count; i++) {
        int index = 10 + i;
        target_add(target, palette[index * 3], palette[index * 3 + 1], palette[index * 3 + 2], index);
    }
    target_add(target, 255, 255, 255, 255);
}

static int nearest_colour(const struct palette_target *target, int red, int green, int blue)
{
    int i, best = 0;
    long best_distance = -1;

    for (i = 0; i < target->count; i++) {
        long dr = red - target->red[i];
        long dg = green - target->green[i];
        long db = blue - target->blue[i];
        long distance = dr * dr + dg * dg + db * db;
        if (best_distance < 0 || distance < best_distance) {
            best_distance = distance;
            best = i;
            if (distance == 0) {
                break;
            }
        }
    }
    return target->index[best];
}

#define COLOUR_CACHE_SIZE 65536u

struct colour_cache_entry {
    unsigned int key;
    unsigned char index;
};

static void map_pixels(const unsigned char *rgba, int width, int height, const struct palette_target *target,
                       unsigned char *out)
{
    struct colour_cache_entry *cache =
        (struct colour_cache_entry *)calloc(COLOUR_CACHE_SIZE, sizeof(struct colour_cache_entry));
    int at, count = width * height;

    for (at = 0; at < count; at++) {
        const unsigned char *pixel = rgba + at * 4;
        int red = pixel[0], green = pixel[1], blue = pixel[2];
        int index;

        if (pixel[3] < 128) {
            out[at] = 0;
            continue;
        }
        if (cache != NULL) {
            unsigned int key = 0x01000000u | ((unsigned int)red << 16) | ((unsigned int)green << 8)
                               | (unsigned int)blue;
            unsigned int slot = ((key * 2654435761u) >> 16) & (COLOUR_CACHE_SIZE - 1);
            if (cache[slot].key == key) {
                index = cache[slot].index;
            } else {
                index = nearest_colour(target, red, green, blue);
                cache[slot].key = key;
                cache[slot].index = (unsigned char)index;
            }
        } else {
            index = nearest_colour(target, red, green, blue);
        }
        out[at] = (unsigned char)index;
    }
    free(cache);
}

/* Median cut for pictures without a palette of their own. */
struct colour_bin {
    int red, green, blue;
    unsigned int count;
};

struct colour_box {
    int start, end;
    int rmin, rmax, gmin, gmax, bmin, bmax;
    unsigned int count;
};

static int bin_channel(const struct colour_bin *bin, int channel)
{
    return channel == 0 ? bin->red : channel == 1 ? bin->green : bin->blue;
}

static void sort_bins(struct colour_bin *bins, int left, int right, int channel)
{
    int i, j, pivot;
    struct colour_bin temporary;

    if (right - left <= 16) {
        for (i = left + 1; i <= right; i++) {
            temporary = bins[i];
            for (j = i - 1; j >= left && bin_channel(&bins[j], channel) > bin_channel(&temporary, channel); j--) {
                bins[j + 1] = bins[j];
            }
            bins[j + 1] = temporary;
        }
        return;
    }
    pivot = bin_channel(&bins[(left + right) / 2], channel);
    i = left;
    j = right;
    while (i <= j) {
        while (bin_channel(&bins[i], channel) < pivot) {
            i++;
        }
        while (bin_channel(&bins[j], channel) > pivot) {
            j--;
        }
        if (i <= j) {
            temporary = bins[i];
            bins[i] = bins[j];
            bins[j] = temporary;
            i++;
            j--;
        }
    }
    if (left < j) {
        sort_bins(bins, left, j, channel);
    }
    if (i < right) {
        sort_bins(bins, i, right, channel);
    }
}

static void box_bounds(const struct colour_bin *bins, struct colour_box *box)
{
    int i;

    box->rmin = box->gmin = box->bmin = 255;
    box->rmax = box->gmax = box->bmax = 0;
    box->count = 0;
    for (i = box->start; i < box->end; i++) {
        if (bins[i].red < box->rmin) box->rmin = bins[i].red;
        if (bins[i].red > box->rmax) box->rmax = bins[i].red;
        if (bins[i].green < box->gmin) box->gmin = bins[i].green;
        if (bins[i].green > box->gmax) box->gmax = bins[i].green;
        if (bins[i].blue < box->bmin) box->bmin = bins[i].blue;
        if (bins[i].blue > box->bmax) box->bmax = bins[i].blue;
        box->count += bins[i].count;
    }
}

static int make_adaptive_palette(const unsigned char *rgba, int width, int height, unsigned char *palette)
{
    unsigned int *counts = (unsigned int *)calloc(1u << 15, sizeof(unsigned int));
    struct colour_bin *bins = NULL;
    struct colour_box *boxes = NULL;
    int at, count = width * height, nonzero = 0, i, n, box_count;

    memset(palette, 0, 768);
    palette[255 * 3] = palette[255 * 3 + 1] = palette[255 * 3 + 2] = 255;
    if (counts == NULL) {
        return 0;
    }
    for (at = 0; at < count; at++) {
        const unsigned char *pixel = rgba + at * 4;
        unsigned int key;
        if (pixel[3] < 128) {
            continue;
        }
        key = ((unsigned int)(pixel[0] >> 3) << 10) | ((unsigned int)(pixel[1] >> 3) << 5)
              | (unsigned int)(pixel[2] >> 3);
        counts[key]++;
    }
    for (at = 0; at < (1 << 15); at++) {
        nonzero += counts[at] != 0;
    }
    if (nonzero == 0) {
        free(counts);
        return 0;
    }
    bins = (struct colour_bin *)malloc((size_t)nonzero * sizeof(*bins));
    boxes = (struct colour_box *)malloc(235 * sizeof(*boxes));
    if (bins == NULL || boxes == NULL) {
        free(counts);
        free(bins);
        free(boxes);
        return 0;
    }
    n = 0;
    for (at = 0; at < (1 << 15); at++) {
        int red, green, blue;
        if (counts[at] == 0) {
            continue;
        }
        red = (at >> 10) & 31;
        green = (at >> 5) & 31;
        blue = at & 31;
        bins[n].red = (red << 3) | (red >> 2);
        bins[n].green = (green << 3) | (green >> 2);
        bins[n].blue = (blue << 3) | (blue >> 2);
        bins[n].count = counts[at];
        n++;
    }
    free(counts);
    boxes[0].start = 0;
    boxes[0].end = n;
    box_bounds(bins, &boxes[0]);
    box_count = 1;
    while (box_count < 235) {
        int best = -1, best_span = 0, channel = 0, split, cumulative = 0, half;
        double best_score = 0.0;
        int rspan, gspan, bspan;

        for (i = 0; i < box_count; i++) {
            int span;
            double score;
            if (boxes[i].end - boxes[i].start <= 1) {
                continue;
            }
            rspan = boxes[i].rmax - boxes[i].rmin;
            gspan = boxes[i].gmax - boxes[i].gmin;
            bspan = boxes[i].bmax - boxes[i].bmin;
            span = rspan > gspan ? rspan : gspan;
            if (bspan > span) span = bspan;
            score = (double)span * (double)boxes[i].count;
            if (span > 0 && score > best_score) {
                best_score = score;
                best = i;
                best_span = span;
            }
        }
        if (best < 0) {
            break;
        }
        rspan = boxes[best].rmax - boxes[best].rmin;
        gspan = boxes[best].gmax - boxes[best].gmin;
        bspan = boxes[best].bmax - boxes[best].bmin;
        channel = rspan >= gspan && rspan >= bspan ? 0 : gspan >= bspan ? 1 : 2;
        (void)best_span;
        sort_bins(bins, boxes[best].start, boxes[best].end - 1, channel);
        half = (int)(boxes[best].count / 2);
        split = boxes[best].start + 1;
        for (i = boxes[best].start; i < boxes[best].end - 1; i++) {
            cumulative += (int)bins[i].count;
            if (cumulative >= half) {
                split = i + 1;
                break;
            }
        }
        if (split <= boxes[best].start) split = boxes[best].start + 1;
        if (split >= boxes[best].end) split = boxes[best].end - 1;
        boxes[box_count].start = split;
        boxes[box_count].end = boxes[best].end;
        boxes[best].end = split;
        box_bounds(bins, &boxes[best]);
        box_bounds(bins, &boxes[box_count]);
        box_count++;
    }
    for (i = 0; i < box_count; i++) {
        double red = 0.0, green = 0.0, blue = 0.0, total = 0.0;
        int index = 10 + i;
        for (at = boxes[i].start; at < boxes[i].end; at++) {
            red += (double)bins[at].red * bins[at].count;
            green += (double)bins[at].green * bins[at].count;
            blue += (double)bins[at].blue * bins[at].count;
            total += bins[at].count;
        }
        if (total < 1.0) total = 1.0;
        palette[index * 3] = (unsigned char)(red / total + 0.5);
        palette[index * 3 + 1] = (unsigned char)(green / total + 0.5);
        palette[index * 3 + 2] = (unsigned char)(blue / total + 0.5);
    }
    free(bins);
    free(boxes);
    return box_count;
}

static unsigned char *resize_rgba(const unsigned char *source, int source_width, int source_height, int width, int height)
{
    unsigned char *result = (unsigned char *)malloc((size_t)width * height * 4);
    int x, y, channel;

    if (result == NULL) {
        return NULL;
    }
    for (y = 0; y < height; y++) {
        double fy = ((double)y + 0.5) * source_height / height - 0.5;
        int y0, y1;
        double ty;
        if (fy < 0.0) fy = 0.0;
        if (fy > source_height - 1) fy = source_height - 1;
        y0 = (int)fy;
        y1 = y0 + 1 < source_height ? y0 + 1 : source_height - 1;
        ty = fy - y0;
        for (x = 0; x < width; x++) {
            double fx = ((double)x + 0.5) * source_width / width - 0.5;
            int x0, x1;
            double tx;
            const unsigned char *p00, *p10, *p01, *p11;
            unsigned char *out = result + ((size_t)y * width + x) * 4;
            if (fx < 0.0) fx = 0.0;
            if (fx > source_width - 1) fx = source_width - 1;
            x0 = (int)fx;
            x1 = x0 + 1 < source_width ? x0 + 1 : source_width - 1;
            tx = fx - x0;
            p00 = source + ((size_t)y0 * source_width + x0) * 4;
            p10 = source + ((size_t)y0 * source_width + x1) * 4;
            p01 = source + ((size_t)y1 * source_width + x0) * 4;
            p11 = source + ((size_t)y1 * source_width + x1) * 4;
            for (channel = 0; channel < 4; channel++) {
                double top = p00[channel] * (1.0 - tx) + p10[channel] * tx;
                double bottom = p01[channel] * (1.0 - tx) + p11[channel] * tx;
                int value = (int)(top * (1.0 - ty) + bottom * ty + 0.5);
                if (value < 0) value = 0;
                if (value > 255) value = 255;
                out[channel] = (unsigned char)value;
            }
        }
    }
    return result;
}

int image_is_picture_file(const char *path)
{
    FILE *file;
    long file_size;
    unsigned char *file_data;
    int width = 0, height = 0, channels = 0, ok;

    if (path == NULL || path[0] == 0) {
        return 0;
    }
    file = fopen(path, "rb");
    if (file == NULL) {
        return 0;
    }
    if (fseek(file, 0, SEEK_END) != 0 || (file_size = ftell(file)) <= 0 || file_size > 64 * 1024 * 1024
        || fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return 0;
    }
    file_data = (unsigned char *)malloc((size_t)file_size);
    if (file_data == NULL || fread(file_data, 1, (size_t)file_size, file) != (size_t)file_size) {
        free(file_data);
        fclose(file);
        return 0;
    }
    fclose(file);
    ok = stbi_info_from_memory(file_data, (int)file_size, &width, &height, &channels) != 0 && width > 0
         && height > 0;
    free(file_data);
    return ok;
}

static unsigned int png_u32(const unsigned char *at)
{
    return ((unsigned int)at[0] << 24) | ((unsigned int)at[1] << 16) | ((unsigned int)at[2] << 8) | at[3];
}

static int png_paeth(int left, int up, int upper_left)
{
    int distance = left + up - upper_left;
    int to_left = abs(distance - left), to_up = abs(distance - up), to_corner = abs(distance - upper_left);

    if (to_left <= to_up && to_left <= to_corner) {
        return left;
    }
    return to_up <= to_corner ? up : upper_left;
}

/* An indexed PNG whose palette is the same as the one of the game keeps its indices, also where two entries have the
 * same colour. Image programs and stb_image turn the pixels into colours, which cannot tell such entries apart. */
static int load_indexed_png(const unsigned char *file, int size, int width, int height, const unsigned char *palette,
                            struct image_pixels *out)
{
    static const unsigned char signature[8] = {0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a};
    unsigned char png_palette[768], transparency[256];
    unsigned char *idat = NULL, *inflated = NULL, *pixels = NULL, *above = NULL;
    int palette_entries = 0, transparency_entries = 0, idat_length = 0, inflated_length = 0;
    int png_width = 0, png_height = 0, pos, at, x, y, row_length;
    int depth = 0, colour_type = -1, compression = -1, filter = -1, interlace = -1;

    if (size < 8 || memcmp(file, signature, 8) != 0) {
        return 0;
    }
    memset(png_palette, 0, sizeof(png_palette));
    memset(transparency, 255, sizeof(transparency));
    for (pos = 8; pos + 12 <= size;) {
        unsigned int length = png_u32(file + pos);
        const unsigned char *kind = file + pos + 4, *data = file + pos + 8;

        if (length > (unsigned int)(size - pos - 12)) {
            return 0;
        }
        if (memcmp(kind, "IHDR", 4) == 0) {
            if (length < 13) {
                return 0;
            }
            png_width = (int)png_u32(data);
            png_height = (int)png_u32(data + 4);
            depth = data[8];
            colour_type = data[9];
            compression = data[10];
            filter = data[11];
            interlace = data[12];
        } else if (memcmp(kind, "PLTE", 4) == 0) {
            if (length > sizeof(png_palette) || length % 3 != 0) {
                return 0;
            }
            memcpy(png_palette, data, length);
            palette_entries = (int)(length / 3);
        } else if (memcmp(kind, "tRNS", 4) == 0) {
            if (length > sizeof(transparency)) {
                return 0;
            }
            memcpy(transparency, data, length);
            transparency_entries = (int)length;
        } else if (memcmp(kind, "IDAT", 4) == 0) {
            if ((unsigned int)idat_length + length > 64u * 1024u * 1024u) {
                return 0;
            }
            idat_length += (int)length;
        } else if (memcmp(kind, "IEND", 4) == 0) {
            break;
        }
        pos += 12 + (int)length;
    }
    if (png_width <= 0 || png_height <= 0 || png_width > 8192 || png_height > 8192
        || (long long)png_width * png_height > 64ll * 1024 * 1024
        || depth != 8 || colour_type != 3 || compression != 0 || filter != 0 || interlace != 0
        || palette_entries <= 0 || idat_length <= 0) {
        return 0;
    }
    if (width > 0 && height > 0 && (width != png_width || height != png_height)) {
        return 0; /* scaling needs the colours */
    }
    idat = (unsigned char *)malloc((size_t)idat_length);
    if (idat == NULL) {
        return 0;
    }
    at = 0;
    for (pos = 8; pos + 12 <= size;) {
        unsigned int length = png_u32(file + pos);
        const unsigned char *kind = file + pos + 4, *data = file + pos + 8;

        if (length > (unsigned int)(size - pos - 12)) {
            free(idat);
            return 0;
        }
        if (memcmp(kind, "IDAT", 4) == 0) {
            memcpy(idat + at, data, length);
            at += (int)length;
        } else if (memcmp(kind, "IEND", 4) == 0) {
            break;
        }
        pos += 12 + (int)length;
    }
    inflated = (unsigned char *)stbi_zlib_decode_malloc((const char *)idat, idat_length, &inflated_length);
    free(idat);
    row_length = png_width + 1;
    if (inflated == NULL || (long long)inflated_length < (long long)row_length * png_height) {
        free(inflated);
        return 0;
    }
    pixels = (unsigned char *)malloc((size_t)png_width * png_height);
    above = (unsigned char *)calloc((size_t)png_width, 1);
    if (pixels == NULL || above == NULL) {
        free(inflated);
        free(pixels);
        free(above);
        return 0;
    }
    for (y = 0; y < png_height; y++) {
        const unsigned char *from = inflated + (size_t)y * row_length;
        unsigned char *row = pixels + (size_t)y * png_width;
        int kind = from[0];

        if (kind < 0 || kind > 4) {
            free(inflated);
            free(pixels);
            free(above);
            return 0;
        }
        for (x = 0; x < png_width; x++) {
            int left = x > 0 ? row[x - 1] : 0, up = above[x], corner = x > 0 ? above[x - 1] : 0;
            int value = from[1 + x];

            if (kind == 1) {
                value += left;
            } else if (kind == 2) {
                value += up;
            } else if (kind == 3) {
                value += (left + up) / 2;
            } else if (kind == 4) {
                value += png_paeth(left, up, corner);
            }
            row[x] = (unsigned char)value;
        }
        memcpy(above, row, (size_t)png_width);
    }
    free(inflated);
    free(above);
    for (at = 0; at < png_width * png_height; at++) {
        int index = pixels[at];
        int alpha = index < transparency_entries ? transparency[index] : 255;

        if (alpha < 128) {
            pixels[at] = 0;
            continue;
        }
        if (index >= palette_entries || (index != 255 && (index < 10 || index > 244))) {
            free(pixels);
            return 0;
        }
        if (index == 255) {
            int white = png_palette[index * 3] == 255 && png_palette[index * 3 + 1] == 255
                        && png_palette[index * 3 + 2] == 255;
            int matches = png_palette[index * 3] == palette[index * 3]
                          && png_palette[index * 3 + 1] == palette[index * 3 + 1]
                          && png_palette[index * 3 + 2] == palette[index * 3 + 2];
            if (!white && !matches) {
                free(pixels);
                return 0;
            }
        } else if (png_palette[index * 3] != palette[index * 3]
                   || png_palette[index * 3 + 1] != palette[index * 3 + 1]
                   || png_palette[index * 3 + 2] != palette[index * 3 + 2]) {
            free(pixels);
            return 0;
        }
    }
    out->width = png_width;
    out->height = png_height;
    out->pixels = pixels;
    memcpy(out->palette, palette, sizeof(out->palette));
    return 1;
}

int image_load(const char *path, int width, int height, const unsigned char *palette, struct image_pixels *out)
{
    FILE *file;
    long file_size;
    unsigned char *file_data = NULL, *rgba = NULL, *resized = NULL, *indexed = NULL;
    int image_width = 0, image_height = 0, channels = 0;

    if (out == NULL) {
        return 0;
    }
    memset(out, 0, sizeof(*out));
    if (path == NULL || path[0] == 0) {
        return 0;
    }
    file = fopen(path, "rb");
    if (file == NULL) {
        return 0;
    }
    if (fseek(file, 0, SEEK_END) != 0 || (file_size = ftell(file)) <= 0 || file_size > 64 * 1024 * 1024
        || fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return 0;
    }
    file_data = (unsigned char *)malloc((size_t)file_size);
    if (file_data == NULL || fread(file_data, 1, (size_t)file_size, file) != (size_t)file_size) {
        free(file_data);
        fclose(file);
        return 0;
    }
    fclose(file);
    if (palette != NULL && load_indexed_png(file_data, (int)file_size, width, height, palette, out)) {
        free(file_data);
        return 1;
    }
    rgba = stbi_load_from_memory(file_data, (int)file_size, &image_width, &image_height, &channels, 4);
    free(file_data);
    if (rgba == NULL || image_width <= 0 || image_height <= 0) {
        if (rgba != NULL) {
            stbi_image_free(rgba);
        }
        return 0;
    }
    if (width > 0 && height > 0 && (image_width != width || image_height != height)) {
        resized = resize_rgba(rgba, image_width, image_height, width, height);
        stbi_image_free(rgba);
        rgba = resized;
        if (rgba == NULL) {
            return 0;
        }
        image_width = width;
        image_height = height;
    }
    indexed = (unsigned char *)malloc((size_t)image_width * image_height);
    if (indexed == NULL) {
        stbi_image_free(rgba);
        return 0;
    }
    memset(out->palette, 0, sizeof(out->palette));
    if (palette != NULL) {
        struct palette_target target;
        memcpy(out->palette, palette, sizeof(out->palette));
        target_from_palette(palette, &target);
        map_pixels(rgba, image_width, image_height, &target, indexed);
    } else {
        struct palette_target target;
        int colours = make_adaptive_palette(rgba, image_width, image_height, out->palette);
        target_from_adaptive(out->palette, colours, &target);
        map_pixels(rgba, image_width, image_height, &target, indexed);
    }
    stbi_image_free(rgba);
    out->width = image_width;
    out->height = image_height;
    out->pixels = indexed;
    return 1;
}

void image_free(struct image_pixels *image)
{
    if (image == NULL) {
        return;
    }
    free(image->pixels);
    image->pixels = NULL;
    image->width = image->height = 0;
}

struct sheet_layout {
    const char *name;
    int block_size, width, height, blocks;
};

static const struct sheet_layout sheet_layouts[] = {
    {"helm1.edy", 0x1000, 64, 64, 78},
    {"compicon.edy", 0x400, 32, 32, 40},
    {"flagpics.edy", 0x800, 64, 32, 24},
    {"resulcar.edy", 0xf00, 128, 30, 13},
    {"redbloks.edy", 0x441, 33, 33, 29},
    {"racebutt.edy", 400, 20, 20, 100},
    {"tcars16a.edy", 64, 8, 8, 208},
    {"tcars16b.edy", 64, 8, 8, 208},
    {"sponpics.edy", 0x100, 16, 16, 3},
    {"spons\\visor.edy", 5250, 105, 50, 26},
    {"spons\\chin1.edy", 3744, 104, 36, 26},
    {"spons\\topcrsh.edy", 1458, 81, 18, 26},
    {"spons\\rearwing.edy", 1740, 87, 20, 26},
    {"spons\\car_top1.edy", 2400, 20, 120, 26},
    {"spons\\sidecar.edy", 999, 37, 27, 26},
    {"spons\\legs_gen.edy", 999, 37, 27, 26},
    {"spons\\tleftarm.edy", 720, 30, 24, 26},
    {"spons\\bleftarm.edy", 756, 36, 21, 26},
    {"spons\\shldr.edy", 693, 33, 21, 26},
    {"spons\\brghtarm.edy", 950, 38, 25, 26},
    {"spons\\sidecrsh.edy", 1100, 50, 22, 26},
    {"spons\\fwings.edy", 3294, 61, 54, 26},
    {"spons\\general.edy", 999, 37, 27, 26}
};

static int is_pcx_name(const char *name)
{
    const char *dot = last_extension(name);

    return dot != NULL && same_name(dot, ".pcx");
}

static int read_pcx_for_override(const char *name, unsigned char *header, unsigned char *palette, int *width,
                                 int *height)
{
    FILE *file = fopen(name, "rb");
    long size;

    if (file == NULL) {
        return 0;
    }
    if (fseek(file, 0, SEEK_END) != 0 || (size = ftell(file)) < 0x80 + 0x300 || fseek(file, 0, SEEK_SET) != 0
        || fread(header, 1, 0x80, file) != 0x80 || header[0] != 0x0a || fseek(file, size - 0x300, SEEK_SET) != 0
        || fread(palette, 1, 0x300, file) != 0x300) {
        fclose(file);
        return 0;
    }
    fclose(file);
    *width = (int)(short)(header[0x42] | (header[0x43] << 8));
    *height = (int)(short)(header[10] | (header[11] << 8));
    return *width > 0 && *width <= 4096 && *height > 0 && *height <= 4096;
}

int image_encode_pcx(const char *name, unsigned char *out, int size)
{
    char found[IMAGE_PATH_MAX];
    unsigned char header[128], palette[768];
    struct image_pixels image;
    int width = 0, height = 0, original, at, r, c;

    if (name == NULL || out == NULL || size < 0x80 || !is_pcx_name(name)
        || image_find_page(name, found, sizeof(found)) != 1) {
        return 0;
    }
    original = read_pcx_for_override(name, header, palette, &width, &height);
    if (original) {
        /* The menu strip is drawn as 21 rows by draw_menu_strip, though its header says 20. */
        if (same_name(name, "mtcstrip.pcx") && width == 640 && height == 20) {
            height = 21;
        }
        if (!image_load(found, width, height, palette, &image)) {
            return 0;
        }
    } else {
        fill_block_palette(palette);
        if (!image_load(found, 0, 0, palette, &image)) {
            return 0;
        }
        width = image.width;
        height = image.height;
        memset(header, 0, sizeof(header));
        header[0] = 0x0a;
        header[1] = 5;
        header[2] = 1;
        header[3] = 8;
        header[8] = (unsigned char)((width - 1) & 255);
        header[9] = (unsigned char)((width - 1) >> 8);
        header[10] = (unsigned char)((height - 1) & 255);
        header[11] = (unsigned char)((height - 1) >> 8);
        header[65] = 1;
        header[66] = (unsigned char)(width & 255);
        header[67] = (unsigned char)(width >> 8);
    }
    memcpy(out, header, 0x80);
    at = 0x80;
    for (r = 0; r < height; r++) {
        const unsigned char *row = image.pixels + (size_t)r * width;
        c = 0;
        while (c < width) {
            unsigned char value = row[c];
            int run = 1;
            while (c + run < width && run < 63 && row[c + run] == value) {
                run++;
            }
            if (run > 1 || value >= 0xc0) {
                if (at + 2 > size) {
                    image_free(&image);
                    return 0;
                }
                out[at++] = (unsigned char)(0xc0 | run);
                out[at++] = value;
            } else {
                if (at + 1 > size) {
                    image_free(&image);
                    return 0;
                }
                out[at++] = value;
            }
            c += run;
        }
    }
    image_free(&image);
    if (at + 769 <= size) {
        out[at++] = 0x0c;
        memcpy(out + at, palette, 768);
    }
    return 1;
}

static const struct sheet_layout *find_layout(const char *sheet)
{
    int i;

    if (sheet == NULL) {
        return NULL;
    }
    for (i = 0; i < (int)(sizeof(sheet_layouts) / sizeof(sheet_layouts[0])); i++) {
        if (same_name(sheet, sheet_layouts[i].name)) {
            return &sheet_layouts[i];
        }
    }
    return NULL;
}

int image_decode_block(const char *sheet, const char *path, int block_size, unsigned char *out)
{
    const struct sheet_layout *layout = find_layout(sheet);
    struct image_pixels image;
    unsigned char palette[768];
    int width = 0, height = 0;

    if (path == NULL || out == NULL || block_size <= 0) {
        return 0;
    }
    if (layout != NULL && layout->block_size == block_size) {
        width = layout->width;
        height = layout->height;
    }
    fill_block_palette(palette);
    if (!image_load(path, width, height, palette, &image)) {
        return 0;
    }
    if (image.width * image.height != block_size) {
        image_free(&image);
        return 0;
    }
    memcpy(out, image.pixels, (size_t)block_size);
    image_free(&image);
    return 1;
}

int image_apply_sheet(const char *sheet, void *buffer, int size)
{
    const struct sheet_layout *layout = find_layout(sheet);
    unsigned char *bytes = (unsigned char *)buffer;
    char found[IMAGE_PATH_MAX];
    int blocks, i, changed = 0;

    if (layout == NULL || buffer == NULL || size <= 0 || layout->block_size <= 0) {
        return 0;
    }
    blocks = size / layout->block_size;
    if (blocks > layout->blocks) {
        blocks = layout->blocks;
    }
    for (i = 0; i < blocks; i++) {
        if (image_find_block(sheet, i, found, sizeof(found)) == 1
            && image_decode_block(sheet, found, layout->block_size, bytes + (size_t)i * layout->block_size)) {
            changed++;
        }
    }
    return changed;
}

int image_sheet_has_overrides(const char *sheet, int size)
{
    const struct sheet_layout *layout = find_layout(sheet);
    char found[IMAGE_PATH_MAX];
    int blocks, i;

    if (layout == NULL || size <= 0 || layout->block_size <= 0) {
        return 0;
    }
    blocks = size / layout->block_size;
    if (blocks > layout->blocks) {
        blocks = layout->blocks;
    }
    for (i = 0; i < blocks; i++) {
        if (image_find_block(sheet, i, found, sizeof(found)) == 1) {
            return 1;
        }
    }
    return 0;
}

int image_load_sheet_only(const char *sheet, void *buffer, int size)
{
    const struct sheet_layout *layout = find_layout(sheet);

    if (layout == NULL || buffer == NULL || size <= 0 || !image_sheet_has_overrides(sheet, size)) {
        return 0;
    }
    memset(buffer, 0, (size_t)size);
    return image_apply_sheet(sheet, buffer, size) > 0;
}
