/* Draws the shapes of icon_art.h: fills and strokes with smooth edges, lit from the upper left like the embossed gold of
 * the original.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "icons.h"

#define ROWS 5 /* lines looked at for each line of pixels */

static const char *const shapes[ICON_COUNT] = {
#define ICON(name, shape) shape,
#include "icon_art.h"
#undef ICON
};

struct point {
    float x, y;
};

struct outline { /* closed for a fill, open or closed for a stroke */
    int first, count;
};

struct path {
    struct point *points;
    struct outline *outlines;
    int point_count, point_room, outline_count, outline_room;
    int failed;
};

struct colour { /* from the top of the icon to its bottom; metal decides how strongly the edges are lit */
    char name;
    unsigned char top[3], bottom[3];
    float metal;
};

static const struct colour colours[] = {
    {'g', {255, 238, 122}, {226, 164, 30}, 1.0f},  /* gold */
    {'h', {255, 246, 200}, {244, 208, 112}, 0.5f}, /* gold in the light */
    {'d', {98, 60, 8}, {58, 32, 4}, 0.3f},       /* cut into the gold */
    {'r', {238, 58, 46}, {176, 18, 22}, 0.5f},     /* red */
    {'w', {255, 255, 255}, {214, 221, 230}, 0.4f}, /* white */
    {'b', {92, 148, 222}, {40, 84, 160}, 0.4f},    /* blue */
    {'n', {42, 62, 98}, {22, 34, 60}, 0.3f},       /* navy */
    {'v', {92, 184, 74}, {34, 112, 40}, 0.4f},     /* green */
    {'k', {48, 52, 60}, {16, 18, 24}, 0.4f},       /* black */
    {'y', {176, 186, 198}, {104, 114, 128}, 0.7f}, /* steel */
    {'s', {240, 190, 146}, {206, 146, 104}, 0.3f}, /* skin */
    {'m', {126, 78, 44}, {76, 42, 22}, 0.3f},      /* brown */
    {'o', {255, 170, 62}, {226, 92, 24}, 0.4f},    /* orange */
    {'e', {255, 224, 70}, {238, 172, 20}, 0.5f},   /* yellow */
    {'c', {255, 246, 214}, {236, 216, 160}, 0.3f}, /* paper */
};

unsigned icon_hash(const unsigned char *pixels, int count)
{
    unsigned hash = 2166136261u;

    while (count-- > 0) {
        hash = (hash ^ *pixels++) * 16777619u;
    }
    return hash;
}

int icon_is_at(const struct icon_place *place, const unsigned char *page)
{
    unsigned hash = 2166136261u;
    int x, y;

    for (y = place->y; y < place->y + place->height; y++) {
        for (x = place->x; x < place->x + place->width; x++) {
            hash = (hash ^ page[y * 640 + x]) * 16777619u;
        }
    }
    return hash == place->hash;
}

/* Paths ----------------------------------------------------------------------------------------------------------- */

static void *grow(void *memory, int *room, int needed, size_t size)
{
    int wanted = *room ? *room : 64;
    void *larger;

    while (wanted < needed) {
        wanted *= 2;
    }
    if (memory != NULL && wanted == *room) {
        return memory;
    }
    larger = realloc(memory, wanted * size);
    if (larger != NULL) {
        *room = wanted;
    }
    return larger;
}

static void start_outline(struct path *path)
{
    struct outline *larger;

    if (path->outline_count > 0 && path->outlines[path->outline_count - 1].count == 0) {
        return;
    }
    larger = grow(path->outlines, &path->outline_room, path->outline_count + 1, sizeof(*larger));
    if (larger == NULL) {
        path->failed = 1;
        return;
    }
    path->outlines = larger;
    larger[path->outline_count].first = path->point_count;
    larger[path->outline_count].count = 0;
    path->outline_count++;
}

static void add_point(struct path *path, float x, float y)
{
    struct point *larger;

    if (path->failed || path->outline_count == 0) {
        return;
    }
    larger = grow(path->points, &path->point_room, path->point_count + 1, sizeof(*larger));
    if (larger == NULL) {
        path->failed = 1;
        return;
    }
    path->points = larger;
    larger[path->point_count].x = x;
    larger[path->point_count].y = y;
    path->point_count++;
    path->outlines[path->outline_count - 1].count++;
}

static void add_arc(struct path *path, float cx, float cy, float rx, float ry, float from, float to)
{
    int steps = 1 + (int)(fabsf(to - from) / 0.13f), i;

    for (i = 0; i <= steps; i++) {
        float angle = from + (to - from) * i / steps;
        add_point(path, cx + rx * cosf(angle), cy + ry * sinf(angle));
    }
}

static void close_outline(struct path *path)
{
    struct outline *last = &path->outlines[path->outline_count - 1];

    if (!path->failed && last->count > 0) {
        add_point(path, path->points[last->first].x, path->points[last->first].y);
        start_outline(path);
    }
}

static void free_path(struct path *path)
{
    free(path->points);
    free(path->outlines);
    memset(path, 0, sizeof(*path));
}

static int numbers(const char **text, float *values, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        char *end;
        values[i] = (float)strtod(*text, &end);
        if (end == *text) {
            return 0;
        }
        *text = end;
    }
    return 1;
}

/* Reads one layer: its colour, the width of its stroke (0 for a fill) and its outlines. Returns 0 behind the last layer. */
static int read_layer(const char **text, char *colour, float *stroke, struct path *path)
{
    const float pi = 3.14159265f;
    float v[6], x = 0, y = 0;
    char command = 0;
    const char *at = *text;

    while (*at == ' ') {
        at++;
    }
    if (*at != '#') {
        return 0;
    }
    *colour = at[1];
    *stroke = 0;
    at += 2;
    path->point_count = path->outline_count = 0;
    start_outline(path);
    while (!path->failed) {
        while (*at == ' ') {
            at++;
        }
        if (*at == 0 || *at == '#') {
            break;
        }
        if (strchr("~MLQCZOEARP", *at) != NULL) {
            command = *at++;
        }
        switch (command) {
        case '~': /* stroke: width */
            if (!numbers(&at, stroke, 1)) return 0;
            break;
        case 'M': /* move: x y; more pairs are lines */
            if (!numbers(&at, v, 2)) return 0;
            start_outline(path);
            add_point(path, x = v[0], y = v[1]);
            command = 'L';
            break;
        case 'L':
            if (!numbers(&at, v, 2)) return 0;
            add_point(path, x = v[0], y = v[1]);
            break;
        case 'Q': /* one control point, then the end */
            if (!numbers(&at, v, 4)) return 0;
            {
                int i;
                for (i = 1; i <= 10; i++) {
                    float t = i / 10.0f, u = 1 - t;
                    add_point(path, u * u * x + 2 * u * t * v[0] + t * t * v[2], u * u * y + 2 * u * t * v[1] + t * t * v[3]);
                }
                x = v[2];
                y = v[3];
            }
            break;
        case 'C': /* two control points, then the end */
            if (!numbers(&at, v, 6)) return 0;
            {
                int i;
                for (i = 1; i <= 14; i++) {
                    float t = i / 14.0f, u = 1 - t;
                    add_point(path, u * u * u * x + 3 * u * u * t * v[0] + 3 * u * t * t * v[2] + t * t * t * v[4],
                              u * u * u * y + 3 * u * u * t * v[1] + 3 * u * t * t * v[3] + t * t * t * v[5]);
                }
                x = v[4];
                y = v[5];
            }
            break;
        case 'Z':
            close_outline(path);
            command = 0;
            break;
        case 'O': /* circle: x y radius */
            if (!numbers(&at, v, 3)) return 0;
            start_outline(path);
            add_arc(path, v[0], v[1], v[2], v[2], 0, 2 * pi);
            close_outline(path);
            break;
        case 'E': /* ellipse: x y radius radius */
            if (!numbers(&at, v, 4)) return 0;
            start_outline(path);
            add_arc(path, v[0], v[1], v[2], v[3], 0, 2 * pi);
            close_outline(path);
            break;
        case 'A': /* part of a circle: x y radius, from and to in degrees, clockwise from the right */
            if (!numbers(&at, v, 5)) return 0;
            start_outline(path);
            add_arc(path, v[0], v[1], v[2], v[2], v[3] * pi / 180, v[4] * pi / 180);
            start_outline(path);
            break;
        case 'R': /* rectangle: x y width height */
            if (!numbers(&at, v, 4)) return 0;
            start_outline(path);
            add_point(path, v[0], v[1]);
            add_point(path, v[0] + v[2], v[1]);
            add_point(path, v[0] + v[2], v[1] + v[3]);
            add_point(path, v[0], v[1] + v[3]);
            close_outline(path);
            break;
        case 'P': /* rectangle with round corners: x y width height radius */
            if (!numbers(&at, v, 5)) return 0;
            start_outline(path);
            add_arc(path, v[0] + v[2] - v[4], v[1] + v[4], v[4], v[4], -pi / 2, 0);
            add_arc(path, v[0] + v[2] - v[4], v[1] + v[3] - v[4], v[4], v[4], 0, pi / 2);
            add_arc(path, v[0] + v[4], v[1] + v[3] - v[4], v[4], v[4], pi / 2, pi);
            add_arc(path, v[0] + v[4], v[1] + v[4], v[4], v[4], pi, pi * 3 / 2);
            close_outline(path);
            break;
        default:
            return 0; /* a mistake in icon_art.h; tests/icons_test.c finds it */
        }
    }
    *text = at;
    return !path->failed;
}

/* Replaces lines by the shape of a pen with a round end that follows them. */
static int stroke_path(const struct path *lines, float width, struct path *result)
{
    int i, k;
    float half = width / 2;

    memset(result, 0, sizeof(*result));
    for (i = 0; i < lines->outline_count; i++) {
        const struct point *p = lines->points + lines->outlines[i].first;
        for (k = 0; k < lines->outlines[i].count; k++) {
            start_outline(result);
            add_arc(result, p[k].x, p[k].y, half, half, 0, 6.2831853f);
            close_outline(result);
            if (k > 0) {
                float dx = p[k].x - p[k - 1].x, dy = p[k].y - p[k - 1].y;
                float length = sqrtf(dx * dx + dy * dy);
                if (length > 0.0001f) {
                    dx *= half / length;
                    dy *= half / length;
                    start_outline(result);
                    add_point(result, p[k - 1].x + dy, p[k - 1].y - dx);
                    add_point(result, p[k].x + dy, p[k].y - dx);
                    add_point(result, p[k].x - dy, p[k].y + dx);
                    add_point(result, p[k - 1].x - dy, p[k - 1].y + dx);
                    close_outline(result);
                }
            }
        }
    }
    return !result->failed;
}

/* Pixels ---------------------------------------------------------------------------------------------------------- */

struct crossing {
    float x;
    int direction;
};

/* From left to right. Not with qsort: src/platform/runtime.c has the one of 1994, and with <stdlib.h>, which declares that
 * of today, the program does not link on Windows. A row has few crossings, mostly in order. */
static void sort_crossings(struct crossing *crossings, int count)
{
    int i, k;

    for (i = 1; i < count; i++) {
        struct crossing next = crossings[i];
        for (k = i; k > 0 && crossings[k - 1].x > next.x; k--) {
            crossings[k] = crossings[k - 1];
        }
        crossings[k] = next;
    }
}

static void add_span(float *row, int width, float from, float to)
{
    int x, first, last;

    if (from < 0) from = 0;
    if (to > width) to = (float)width;
    if (from >= to) {
        return;
    }
    first = (int)from;
    last = (int)to;
    if (first == last) {
        row[first] += (to - from) / ROWS;
        return;
    }
    row[first] += (first + 1 - from) / ROWS;
    for (x = first + 1; x < last; x++) {
        row[x] += 1.0f / ROWS;
    }
    if (last < width) {
        row[last] += (to - last) / ROWS;
    }
}

/* How much of each pixel the path covers. Overlaps count once in a stroke and leave holes in a fill. */
static int cover(const struct path *path, int stroke, int width, int height, float scale, float left, float top, float *mask)
{
    struct crossing *crossings = malloc((path->point_count + 1) * sizeof(*crossings));
    int row, i, k;

    if (crossings == NULL) {
        return 0;
    }
    memset(mask, 0, (size_t)width * height * sizeof(*mask));
    for (row = 0; row < height * ROWS; row++) {
        float y = (row + 0.5f) / ROWS;
        int count = 0, inside = 0;
        for (i = 0; i < path->outline_count; i++) {
            const struct point *p = path->points + path->outlines[i].first;
            int n = path->outlines[i].count;
            for (k = 0; k < n; k++) {
                const struct point *a = &p[k], *b = &p[(k + 1) % n];
                float ay = a->y * scale + top, by = b->y * scale + top;
                if ((ay <= y) != (by <= y)) {
                    float ax = a->x * scale + left, bx = b->x * scale + left;
                    crossings[count].x = ax + (y - ay) * (bx - ax) / (by - ay);
                    crossings[count++].direction = ay < by ? 1 : -1;
                }
            }
        }
        sort_crossings(crossings, count);
        for (i = 0; i + 1 < count; i++) {
            inside += crossings[i].direction;
            if (stroke ? inside != 0 : (i & 1) == 0) {
                add_span(mask + row / ROWS * width, width, crossings[i].x, crossings[i + 1].x);
            }
        }
    }
    free(crossings);
    for (i = 0; i < width * height; i++) {
        if (mask[i] > 1) mask[i] = 1;
    }
    return 1;
}

static void blur_lines(const float *from, float *to, int count, int step, int lines, int line_step, int radius)
{
    int line, i;

    for (line = 0; line < lines; line++, from += line_step, to += line_step) {
        float sum = 0;
        for (i = 0; i < radius && i < count; i++) {
            sum += from[i * step];
        }
        for (i = 0; i < count; i++) {
            if (i + radius < count) sum += from[(i + radius) * step];
            if (i - radius - 1 >= 0) sum -= from[(i - radius - 1) * step];
            to[i * step] = sum / (2 * radius + 1);
        }
    }
}

static void blur(const float *mask, float *result, float *between, int width, int height, int radius)
{
    blur_lines(mask, between, width, 1, height, width, radius);
    blur_lines(between, result, height, width, width, 1, radius);
}

static float at_pixel(const float *mask, int width, int height, int x, int y)
{
    return x < 0 || y < 0 || x >= width || y >= height ? 0 : mask[y * width + x];
}

static void blend(float *pixel, float r, float g, float b, float a)
{
    float keep = 1 - a;

    pixel[0] = pixel[0] * keep + r * a;
    pixel[1] = pixel[1] * keep + g * a;
    pixel[2] = pixel[2] * keep + b * a;
    pixel[3] = pixel[3] * keep + a;
}

static float between_0_and_1(float value)
{
    return value < 0 ? 0 : value > 1 ? 1 : value;
}

static void paint(const struct colour *colour, const float *mask, float *soft, float *spare, float *image, int width,
                  int height, float scale, float top, float bottom)
{
    int radius = scale > 0.8f ? (int)(scale * 0.8f + 0.5f) : 1, shift = (radius + 1) / 2, x, y, i;

    blur(mask, soft, spare, width, height, radius);
    for (y = 0; y < height; y++) { /* the shadow on what lies below */
        for (x = 0; x < width; x++) {
            float shade = at_pixel(soft, width, height, x - radius, y - radius) * 0.55f * (1 - mask[y * width + x]);
            if (shade > 0.004f) {
                blend(image + (y * width + x) * 4, 0.02f, 0.02f, 0.03f, shade);
            }
        }
    }
    for (y = 0; y < height; y++) {
        float down = between_0_and_1((y + 0.5f - top) / (bottom - top));
        for (x = 0; x < width; x++) {
            float covered = mask[y * width + x], light, sheen, c[3];
            if (covered <= 0.002f) {
                continue;
            }
            light = ((at_pixel(soft, width, height, x + shift, y) - at_pixel(soft, width, height, x - shift, y)) * 0.6f
                     + (at_pixel(soft, width, height, x, y + shift) - at_pixel(soft, width, height, x, y - shift)) * 0.9f)
                    * 0.75f * colour->metal;
            /* A band of light across the metal, as on the gold of 1996. */
            sheen = (x + (y - top) * 0.9f) / (bottom - top);
            sheen -= floorf(sheen / 0.9f) * 0.9f;
            sheen = sheen > 0.32f && sheen < 0.6f ? 0.13f * colour->metal * between_0_and_1((0.14f - fabsf(sheen - 0.46f)) * 18)
                                                  : 0;
            light += sheen;
            for (i = 0; i < 3; i++) {
                float base = (colour->top[i] + (colour->bottom[i] - colour->top[i]) * down) / 255;
                c[i] = light > 0 ? base + (1 - base) * between_0_and_1(light) * (i == 2 ? 0.8f : 1)
                                 : base * (1 + (light < -0.72f ? -0.72f : light));
            }
            blend(image + (y * width + x) * 4, c[0], c[1], c[2], covered);
        }
    }
}

static int bounds(const char *shape, float box[4])
{
    struct path path = {0};
    float stroke;
    char colour;
    int i, found = 0;

    memset(box, 0, 4 * sizeof(*box));
    while (read_layer(&shape, &colour, &stroke, &path)) {
        for (i = 0; i < path.point_count; i++) {
            float x = path.points[i].x, y = path.points[i].y, half = stroke / 2;
            if (!found || x - half < box[0]) box[0] = x - half;
            if (!found || y - half < box[1]) box[1] = y - half;
            if (!found || x + half > box[2]) box[2] = x + half;
            if (!found || y + half > box[3]) box[3] = y + half;
            found = 1;
        }
    }
    free_path(&path);
    while (*shape == ' ') {
        shape++;
    }
    return found && *shape == 0 && box[2] > box[0] && box[3] > box[1]; /* icon_draw divides by the size */
}

int icon_draw(enum icon icon, int width, int height, unsigned *pixels)
{
    float box[4], scale, left, top, stroke, *image, *mask, *soft, *spare;
    const char *shape;
    struct path path = {0};
    char name;
    int i, area = width * height, done = 1;

    if ((int)icon < 0 || icon >= ICON_COUNT || width < 4 || height < 4 || !bounds(shapes[icon], box)) {
        return 0;
    }
    shape = shapes[icon];
    scale = (width - 2) / (box[2] - box[0]);
    if (scale > (height - 2) / (box[3] - box[1])) {
        scale = (height - 2) / (box[3] - box[1]);
    }
    left = (width - (box[0] + box[2]) * scale) / 2;
    top = (height - (box[1] + box[3]) * scale) / 2;
    image = calloc((size_t)area * 7, sizeof(*image));
    if (image == NULL) {
        return 0;
    }
    mask = image + area * 4;
    soft = mask + area;
    spare = soft + area;
    while (done && read_layer(&shape, &name, &stroke, &path)) {
        const struct colour *colour = NULL;
        if (name == '-') {
            continue; /* counts for the size only */
        }
        for (i = 0; i < (int)(sizeof(colours) / sizeof(colours[0])); i++) {
            if (colours[i].name == name) {
                colour = &colours[i];
            }
        }
        if (stroke > 0) {
            struct path pen;
            done = stroke_path(&path, stroke, &pen) && cover(&pen, 1, width, height, scale, left, top, mask);
            free_path(&pen);
        } else {
            done = cover(&path, 0, width, height, scale, left, top, mask);
        }
        if (done && colour != NULL) {
            paint(colour, mask, soft, spare, image, width, height, scale, box[1] * scale + top, box[3] * scale + top);
        }
        done = done && colour != NULL;
    }
    free_path(&path);
    for (i = 0; i < area; i++) {
        unsigned a = (unsigned)(between_0_and_1(image[i * 4 + 3]) * 255 + 0.5f), c[3];
        int k;
        for (k = 0; k < 3; k++) {
            c[k] = (unsigned)(between_0_and_1(image[i * 4 + k]) * 255 + 0.5f);
            if (c[k] > a) c[k] = a;
        }
        pixels[i] = a << 24 | c[0] << 16 | c[1] << 8 | c[2];
    }
    free(image);
    return done;
}
