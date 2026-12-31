/* See canvas.h. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas.h"

#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#ifdef _MSC_VER
#pragma warning(push, 0)
#else
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#endif
#include "../../third_party/stb_truetype.h"
#ifdef _MSC_VER
#pragma warning(pop)
#else
#pragma clang diagnostic pop
#endif

#define SMALLER(a, b) ((a) < (b) ? (a) : (b))
#define LARGER(a, b) ((a) > (b) ? (a) : (b))
#define CLIPS 32

struct box {
    int left, top, right, bottom;
};

static struct {
    unsigned int *pixels;
    int width, height;
    float scale;
    struct box clips[CLIPS];
    int clip;
} canvas;

static int cut_texts;
static char cut_text[8][64];

/* Areas ----------------------------------------------------------------------------------------------------------- */

struct area area_of(float x, float y, float w, float h)
{
    struct area area;

    area.x = x;
    area.y = y;
    area.w = w;
    area.h = h;
    return area;
}

struct area inset(struct area area, float x, float y)
{
    return area_of(area.x + x, area.y + y, area.w - 2 * x, area.h - 2 * y);
}

struct area cut_top(struct area *area, float h)
{
    struct area part = area_of(area->x, area->y, area->w, h);

    area->y += h;
    area->h -= h;
    return part;
}

struct area cut_bottom(struct area *area, float h)
{
    area->h -= h;
    return area_of(area->x, area->y + area->h, area->w, h);
}

struct area cut_left(struct area *area, float w)
{
    struct area part = area_of(area->x, area->y, w, area->h);

    area->x += w;
    area->w -= w;
    return part;
}

struct area cut_right(struct area *area, float w)
{
    area->w -= w;
    return area_of(area->x + area->w, area->y, w, area->h);
}

struct area column(struct area area, int index, int count, float gap)
{
    float w = (area.w - gap * (count - 1)) / count;

    return area_of(area.x + index * (w + gap), area.y, w, area.h);
}

struct area row_of(struct area area, int index, float height, float gap)
{
    return area_of(area.x, area.y + index * (height + gap), area.w, height);
}

struct area centred(struct area area, float w, float h)
{
    return area_of(area.x + (area.w - w) / 2, area.y + (area.h - h) / 2, w, h);
}

/* Pixels ---------------------------------------------------------------------------------------------------------- */

colour fade(colour of, float share)
{
    share = share < 0 ? 0 : share > 1 ? 1 : share;
    return (of & 0xFFFFFF) | (colour)((of >> 24) * share + 0.5f) << 24;
}

static unsigned int mix(unsigned int under, unsigned int over, unsigned int share) /* of 256 */
{
    unsigned int red_blue = ((under & 0xFF00FF) * (256 - share) + (over & 0xFF00FF) * share) >> 8;
    unsigned int green = ((under & 0x00FF00) * (256 - share) + (over & 0x00FF00) * share) >> 8;

    return (red_blue & 0xFF00FF) | (green & 0x00FF00);
}

colour blend(colour under, colour over, float share)
{
    return 0xFF000000 | mix(under, over, (unsigned int)(256 * (share < 0 ? 0 : share > 1 ? 1 : share)));
}

int is_light(colour of)
{
    return (of >> 16 & 255) * 299 + (of >> 8 & 255) * 587 + (of & 255) * 114 > 150000;
}

static __inline void put(unsigned int *pixel, colour of, unsigned int cover) /* of 256 */
{
    unsigned int alpha = of >> 24;

    alpha = (alpha + (alpha >> 7)) * cover >> 8;
    if (alpha >= 256) {
        *pixel = of & 0xFFFFFF;
    } else if (alpha > 0) {
        *pixel = mix(*pixel, of, alpha);
    }
}

void canvas_begin(unsigned int *pixels, int width, int height, float scale)
{
    canvas.pixels = pixels;
    canvas.width = width;
    canvas.height = height;
    canvas.scale = scale;
    canvas.clip = 0;
    canvas.clips[0].left = canvas.clips[0].top = 0;
    canvas.clips[0].right = width;
    canvas.clips[0].bottom = height;
    if (pixels != NULL) {
        cut_texts = 0;
    }
}

int canvas_is_drawing(void)
{
    return canvas.pixels != NULL;
}

float canvas_scale(void)
{
    return canvas.scale;
}

int canvas_cut_texts(void)
{
    return cut_texts;
}

const char *canvas_cut_text(int number)
{
    return number < 8 ? cut_text[number] : "";
}

/* Edges lie on whole pixels, so that straight lines are sharp. */
static struct box pixels_of(struct area area)
{
    struct box box;

    box.left = (int)floorf(area.x * canvas.scale + 0.5f);
    box.top = (int)floorf(area.y * canvas.scale + 0.5f);
    box.right = (int)floorf((area.x + area.w) * canvas.scale + 0.5f);
    box.bottom = (int)floorf((area.y + area.h) * canvas.scale + 0.5f);
    return box;
}

static struct box both(struct box one, struct box other)
{
    one.left = LARGER(one.left, other.left);
    one.top = LARGER(one.top, other.top);
    one.right = SMALLER(one.right, other.right);
    one.bottom = SMALLER(one.bottom, other.bottom);
    return one;
}

/* The last one there was room for; clip_pop counts the others too. */
static const struct box *clip_now(void)
{
    return &canvas.clips[canvas.clip < CLIPS ? canvas.clip : CLIPS - 1];
}

static struct box clipped(struct box box)
{
    return both(box, *clip_now());
}

void clip_push(struct area area)
{
    if (canvas.clip + 1 < CLIPS) {
        canvas.clips[canvas.clip + 1] = clipped(pixels_of(area));
    }
    canvas.clip++;
}

void clip_pop(void)
{
    canvas.clip--;
}

/* Shapes ---------------------------------------------------------------------------------------------------------- */

static void fill_row(int y, int left, int right, colour of)
{
    unsigned int *row = canvas.pixels + y * canvas.width;
    int x;

    if (of >> 24 == 255) {
        for (x = left; x < right; x++) {
            row[x] = of & 0xFFFFFF;
        }
    } else {
        for (x = left; x < right; x++) {
            put(&row[x], of, 256);
        }
    }
}

void fill(struct area area, colour of)
{
    struct box box = clipped(pixels_of(area));
    int y;

    if (canvas.pixels == NULL || of >> 24 == 0) {
        return;
    }
    for (y = box.top; y < box.bottom; y++) {
        fill_row(y, box.left, box.right, of);
    }
}

/* How far the middle of a pixel is outside of a box with round corners; negative inside. */
static float distance_to(struct box box, float radius, int x, int y)
{
    float half_w = (box.right - box.left) / 2.0f, half_h = (box.bottom - box.top) / 2.0f;
    float dx = fabsf(x + 0.5f - box.left - half_w) - half_w + radius;
    float dy = fabsf(y + 0.5f - box.top - half_h) - half_h + radius;

    if (dx > 0 && dy > 0) {
        return sqrtf(dx * dx + dy * dy) - radius;
    }
    return LARGER(dx, dy) - radius;
}

static unsigned int cover_of(float inside) /* pixels inside of an edge */
{
    return inside <= 0 ? 0 : inside >= 1 ? 256 : (unsigned int)(inside * 256);
}

void fill_round(struct area area, float radius, colour of)
{
    struct box box = pixels_of(area), shown = clipped(box);
    int x, y, r;

    if (canvas.pixels == NULL || of >> 24 == 0) {
        return;
    }
    radius = SMALLER(radius * canvas.scale, SMALLER(box.right - box.left, box.bottom - box.top) / 2.0f);
    r = (int)ceilf(radius);
    for (y = shown.top; y < shown.bottom; y++) {
        unsigned int *row = canvas.pixels + y * canvas.width;

        if (y >= box.top + r && y < box.bottom - r) {
            fill_row(y, shown.left, shown.right, of);
            continue;
        }
        for (x = shown.left; x < SMALLER(box.left + r, shown.right); x++) {
            put(&row[x], of, cover_of(0.5f - distance_to(box, radius, x, y)));
        }
        fill_row(y, LARGER(box.left + r, shown.left), SMALLER(box.right - r, shown.right), of);
        for (x = LARGER(box.right - r, LARGER(shown.left, box.left + r)); x < shown.right; x++) {
            put(&row[x], of, cover_of(0.5f - distance_to(box, radius, x, y)));
        }
    }
}

void frame_round(struct area area, float radius, float line, colour of)
{
    struct box box = pixels_of(area), shown = clipped(box);
    int x, y, r;

    if (canvas.pixels == NULL || of >> 24 == 0) {
        return;
    }
    radius = SMALLER(radius * canvas.scale, SMALLER(box.right - box.left, box.bottom - box.top) / 2.0f);
    line = LARGER(1.0f, floorf(line * canvas.scale + 0.5f));
    r = (int)ceilf(LARGER(radius, line));
    for (y = shown.top; y < shown.bottom; y++) {
        unsigned int *row = canvas.pixels + y * canvas.width;
        int is_middle = y >= box.top + r && y < box.bottom - r;

        for (x = shown.left; x < shown.right; x++) {
            float distance;

            if (is_middle && x >= box.left + r && x < box.right - r) {
                x = box.right - r - 1;
                continue;
            }
            distance = distance_to(box, radius, x, y);
            put(&row[x], of, SMALLER(cover_of(0.5f - distance), cover_of(distance + line + 0.5f)));
        }
    }
}

void fill_gradient(struct area area, colour top, colour bottom)
{
    struct box box = pixels_of(area), shown = clipped(box);
    int x, y;

    if (canvas.pixels == NULL) {
        return;
    }
    for (y = shown.top; y < shown.bottom; y++) {
        float share = (y - box.top + 0.5f) / (box.bottom - box.top);
        float alpha = (top >> 24) + ((bottom >> 24) - (float)(top >> 24)) * share;
        unsigned int *row = canvas.pixels + y * canvas.width;
        colour middle = blend(top, bottom, share) & 0xFFFFFF;

        for (x = shown.left; x < shown.right; x++) {
            /* a little noise hides the steps between two dark colours */
            float noisy = alpha + ((x * 7 + y * 13 & 15) - 7.5f) / 16;

            put(&row[x], middle | (colour)(noisy < 0 ? 0 : noisy > 255 ? 255 : noisy) << 24, 256);
        }
    }
}

void fill_gradient_across(struct area area, colour left, colour right)
{
    struct box box = pixels_of(area), shown = clipped(box);
    int x, y;

    if (canvas.pixels == NULL) {
        return;
    }
    for (x = shown.left; x < shown.right; x++) {
        float share = (x - box.left + 0.5f) / (box.right - box.left);
        float alpha = (left >> 24) + ((right >> 24) - (float)(left >> 24)) * share;
        colour middle = blend(left, right, share) & 0xFFFFFF;

        for (y = shown.top; y < shown.bottom; y++) {
            float noisy = alpha + ((x * 7 + y * 13 & 15) - 7.5f) / 16;

            put(&canvas.pixels[y * canvas.width + x],
                middle | (colour)(noisy < 0 ? 0 : noisy > 255 ? 255 : noisy) << 24, 256);
        }
    }
}

void shadow(struct area area, float radius, float reach, float share)
{
    struct box box = pixels_of(area), shown;
    int x, y, wide;

    if (canvas.pixels == NULL) {
        return;
    }
    reach *= canvas.scale;
    radius *= canvas.scale;
    wide = (int)reach;
    box.top += wide / 4; /* the light comes from above */
    box.bottom += wide / 4;
    shown = box;
    shown.left -= wide;
    shown.top -= wide;
    shown.right += wide;
    shown.bottom += wide;
    shown = clipped(shown);
    for (y = shown.top; y < shown.bottom; y++) {
        unsigned int *row = canvas.pixels + y * canvas.width;

        for (x = shown.left; x < shown.right; x++) {
            float near_edge = 1 - LARGER(0.0f, distance_to(box, radius, x, y)) / reach;

            if (near_edge > 0) {
                row[x] = mix(row[x], 0, (unsigned int)(near_edge * near_edge * share * 256));
            }
        }
    }
}

/* A row of pixels of a shape made of straight edges: how much of each lies inside, from four lines through the row. */
#define SUBROWS 4
#define MOST_CROSSINGS 256

void fill_path(const float *points, int count, colour of)
{
    static float *cover;
    static int room;
    struct box box = {1 << 20, 1 << 20, -(1 << 20), -(1 << 20)};
    int i, x, y, sub;

    if (canvas.pixels == NULL || count < 3) {
        return;
    }
    for (i = 0; i < count; i++) {
        box.left = SMALLER(box.left, (int)floorf(points[2 * i] * canvas.scale));
        box.right = LARGER(box.right, (int)ceilf(points[2 * i] * canvas.scale) + 1);
        box.top = SMALLER(box.top, (int)floorf(points[2 * i + 1] * canvas.scale));
        box.bottom = LARGER(box.bottom, (int)ceilf(points[2 * i + 1] * canvas.scale) + 1);
    }
    box = clipped(box);
    if (box.left >= box.right) {
        return;
    }
    if (room < canvas.width + 2) {
        free(cover);
        room = canvas.width + 2;
        cover = malloc(room * sizeof(*cover));
        if (cover == NULL) {
            room = 0;
            return;
        }
    }
    for (y = box.top; y < box.bottom; y++) {
        unsigned int *row = canvas.pixels + y * canvas.width;

        for (x = box.left; x <= box.right; x++) {
            cover[x] = 0;
        }
        for (sub = 0; sub < SUBROWS; sub++) {
            float line = y + (sub + 0.5f) / SUBROWS, crossings[MOST_CROSSINGS];
            int found = 0, k;

            for (i = 0; i < count && found < MOST_CROSSINGS; i++) {
                const float *a = &points[2 * i], *b = &points[2 * ((i + 1) % count)];
                float ay = a[1] * canvas.scale, by = b[1] * canvas.scale;

                if ((ay <= line) != (by <= line)) {
                    float cross = (a[0] + (b[0] - a[0]) * (line - ay) / (by - ay)) * canvas.scale;

                    for (k = found++; k > 0 && crossings[k - 1] > cross; k--) {
                        crossings[k] = crossings[k - 1];
                    }
                    crossings[k] = cross;
                }
            }
            for (k = 0; k + 1 < found; k += 2) {
                float left = LARGER(crossings[k], (float)box.left), right = SMALLER(crossings[k + 1], (float)box.right);

                for (x = (int)left; x < right; x++) {
                    cover[x] += SMALLER(right, x + 1.0f) - LARGER(left, (float)x);
                }
            }
        }
        for (x = box.left; x < box.right; x++) {
            if (cover[x] > 0) {
                put(&row[x], of, cover_of(cover[x] / SUBROWS));
            }
        }
    }
}

void fill_slanted(struct area area, float slant, colour of)
{
    float points[8];

    points[0] = area.x + slant;
    points[1] = points[3] = area.y;
    points[2] = area.x + area.w + slant;
    points[4] = area.x + area.w;
    points[5] = points[7] = area.y + area.h;
    points[6] = area.x;
    fill_path(points, 4, of);
}

/* A line of any width through points, with round joints. Its parts lie over each other, so their cover is collected
 * first: else a see-through line would be darker at each joint. */
static void stroke(const float *points, int count, int is_closed, float width, unsigned char *cover, int pitch, struct box box)
{
    float half = width / 2;
    int i, x, y, parts = is_closed ? count : count - 1;

    for (i = 0; i < parts; i++) {
        const float *a = &points[2 * i], *b = &points[2 * ((i + 1) % count)];
        float dx = b[0] - a[0], dy = b[1] - a[1], square = dx * dx + dy * dy;
        int top = LARGER(box.top, (int)floorf(SMALLER(a[1], b[1]) - half - 1));
        int bottom = SMALLER(box.bottom, (int)ceilf(LARGER(a[1], b[1]) + half + 1));
        int left = LARGER(box.left, (int)floorf(SMALLER(a[0], b[0]) - half - 1));
        int right = SMALLER(box.right, (int)ceilf(LARGER(a[0], b[0]) + half + 1));

        for (y = top; y < bottom; y++) {
            unsigned char *row = cover + (y - box.top) * pitch - box.left;

            for (x = left; x < right; x++) {
                float px = x + 0.5f - a[0], py = y + 0.5f - a[1], share = square > 0 ? (px * dx + py * dy) / square : 0;
                float inside;
                unsigned int amount;

                share = share < 0 ? 0 : share > 1 ? 1 : share;
                px -= share * dx;
                py -= share * dy;
                inside = half + 0.5f - sqrtf(px * px + py * py);
                if (inside > 0) {
                    amount = inside >= 1 ? 255 : (unsigned int)(inside * 255);
                    if (amount > row[x]) {
                        row[x] = (unsigned char)amount;
                    }
                }
            }
        }
    }
}

void draw_path(const float *points, int count, int is_closed, float width, colour of)
{
    static unsigned char *cover;
    static int room;
    static float *scaled;
    static int scaled_room;
    struct box box = {1 << 20, 1 << 20, -(1 << 20), -(1 << 20)};
    int i, x, y, pitch;

    if (canvas.pixels == NULL || count < 2 || of >> 24 == 0) {
        return;
    }
    if (scaled_room < count) {
        free(scaled);
        scaled = malloc(count * 2 * sizeof(float));
        scaled_room = scaled ? count : 0;
    }
    width = LARGER(1.0f, width * canvas.scale);
    for (i = 0; i < count && scaled != NULL; i++) {
        scaled[2 * i] = points[2 * i] * canvas.scale;
        scaled[2 * i + 1] = points[2 * i + 1] * canvas.scale;
        box.left = SMALLER(box.left, (int)floorf(scaled[2 * i] - width));
        box.right = LARGER(box.right, (int)ceilf(scaled[2 * i] + width));
        box.top = SMALLER(box.top, (int)floorf(scaled[2 * i + 1] - width));
        box.bottom = LARGER(box.bottom, (int)ceilf(scaled[2 * i + 1] + width));
    }
    box = clipped(box);
    pitch = box.right - box.left;
    if (scaled == NULL || pitch <= 0 || box.bottom <= box.top) {
        return;
    }
    if (room < pitch * (box.bottom - box.top)) {
        free(cover);
        room = pitch * (box.bottom - box.top);
        cover = malloc(room);
        if (cover == NULL) {
            room = 0;
            return;
        }
    }
    memset(cover, 0, pitch * (box.bottom - box.top));
    stroke(scaled, count, is_closed, width, cover, pitch, box);
    for (y = box.top; y < box.bottom; y++) {
        const unsigned char *from = cover + (y - box.top) * pitch;
        unsigned int *row = canvas.pixels + y * canvas.width + box.left;

        for (x = 0; x < pitch; x++) {
            if (from[x] != 0) {
                put(&row[x], of, from[x] + (from[x] >> 7));
            }
        }
    }
}

void line_between(float x0, float y0, float x1, float y1, float width, colour of)
{
    float points[4];

    points[0] = x0;
    points[1] = y0;
    points[2] = x1;
    points[3] = y1;
    draw_path(points, 2, 0, width, of);
}

void fill_circle(float x, float y, float radius, colour of)
{
    float cx = x * canvas.scale, cy = y * canvas.scale, r = radius * canvas.scale;
    struct box box;
    int px, py;

    if (canvas.pixels == NULL) {
        return;
    }
    box.left = (int)floorf(cx - r - 1);
    box.right = (int)ceilf(cx + r + 1);
    box.top = (int)floorf(cy - r - 1);
    box.bottom = (int)ceilf(cy + r + 1);
    box = clipped(box);
    for (py = box.top; py < box.bottom; py++) {
        for (px = box.left; px < box.right; px++) {
            float dx = px + 0.5f - cx, dy = py + 0.5f - cy;

            put(&canvas.pixels[py * canvas.width + px], of, cover_of(r + 0.5f - sqrtf(dx * dx + dy * dy)));
        }
    }
}

void draw_ring(float x, float y, float radius, float width, float from, float to, colour of)
{
    float points[2 * 97];
    int i, count = 2 + (int)(94 * (to - from < 1 ? to - from : 1));

    for (i = 0; i <= count; i++) {
        float turn = (from + (to - from) * i / count) * 6.2831853f;

        points[2 * i] = x + sinf(turn) * radius;
        points[2 * i + 1] = y - cosf(turn) * radius;
    }
    if (to > from) {
        draw_path(points, count + 1, 0, width, of);
    }
}

/* Pictures -------------------------------------------------------------------------------------------------------- */

#define KEPT_IMAGES 160

static struct {
    int serial, width, height, used;
    unsigned int *pixels; /* colours already multiplied by their share */
} kept_images[KEPT_IMAGES];
static int image_clock;

/* Smooth in both directions: each new pixel is the average of what it covers, or a mixture of its neighbours. */
static void resample(const float *from, int from_count, int step, float *to, int to_count, int to_step)
{
    float ratio = (float)from_count / to_count, reach = LARGER(1.0f, ratio);
    int i, k, part;

    for (i = 0; i < to_count; i++) {
        float middle = (i + 0.5f) * ratio - 0.5f, sum[4] = {0, 0, 0, 0}, total = 0;

        for (k = (int)ceilf(middle - reach); k <= middle + reach; k++) {
            float share = 1 - fabsf(k - middle) / reach;
            const float *pixel = from + (k < 0 ? 0 : k >= from_count ? from_count - 1 : k) * step;

            /* A curve between the pixels in place of straight lines, so that an enlarged picture has no creases. */
            share = share > 0 ? share * share * (3 - 2 * share) : 0;
            for (part = 0; part < 4; part++) {
                sum[part] += pixel[part] * share;
            }
            total += share;
        }
        for (part = 0; part < 4; part++) {
            to[i * to_step + part] = total > 0 ? sum[part] / total : 0;
        }
    }
}

static unsigned int *scale_image(const struct image *image, int width, int height)
{
    float *first = malloc((size_t)image->width * image->height * 4 * sizeof(float));
    float *second = malloc((size_t)width * image->height * 4 * sizeof(float));
    float *third = malloc((size_t)width * height * 4 * sizeof(float));
    unsigned int *result = malloc((size_t)width * height * sizeof(unsigned int));
    int i, part;

    if (first && second && third && result) {
        for (i = 0; i < image->width * image->height; i++) {
            unsigned int pixel = image->pixels[i];
            float alpha = (pixel >> 24) / 255.0f;

            for (part = 0; part < 3; part++) {
                first[4 * i + part] = (pixel >> 8 * part & 255) * alpha;
            }
            first[4 * i + 3] = alpha * 255;
        }
        for (i = 0; i < image->height; i++) {
            resample(first + i * image->width * 4, image->width, 4, second + i * width * 4, width, 4);
        }
        for (i = 0; i < width; i++) {
            resample(second + i * 4, image->height, width * 4, third + i * 4, height, width * 4);
        }
        for (i = 0; i < width * height; i++) {
            result[i] = (unsigned int)(third[4 * i] + 0.5f) | (unsigned int)(third[4 * i + 1] + 0.5f) << 8
                        | (unsigned int)(third[4 * i + 2] + 0.5f) << 16 | (unsigned int)(third[4 * i + 3] + 0.5f) << 24;
        }
    } else {
        free(result);
        result = NULL;
    }
    free(first);
    free(second);
    free(third);
    return result;
}

static const unsigned int *scaled_image(const struct image *image, int width, int height)
{
    int i, oldest = 0;

    image_clock++;
    for (i = 0; i < KEPT_IMAGES; i++) {
        if (kept_images[i].pixels != NULL && kept_images[i].serial == image->serial && kept_images[i].width == width
            && kept_images[i].height == height) {
            kept_images[i].used = image_clock;
            return kept_images[i].pixels;
        }
        if (kept_images[i].used < kept_images[oldest].used) {
            oldest = i;
        }
    }
    free(kept_images[oldest].pixels);
    kept_images[oldest].pixels = scale_image(image, width, height);
    kept_images[oldest].serial = image->serial;
    kept_images[oldest].width = width;
    kept_images[oldest].height = height;
    kept_images[oldest].used = image_clock;
    return kept_images[oldest].pixels;
}

static void show_image(const struct image *image, struct box whole, struct box frame, float radius, float share)
{
    struct box shown = clipped(frame);
    int width = whole.right - whole.left, height = whole.bottom - whole.top, x, y;
    unsigned int strength = (unsigned int)(share * 256);
    const unsigned int *pixels;

    if (canvas.pixels == NULL || image == NULL || image->pixels == NULL || width <= 0 || height <= 0
        || shown.left >= shown.right || shown.top >= shown.bottom) {
        return;
    }
    pixels = scaled_image(image, width, height);
    if (pixels == NULL) {
        return;
    }
    radius *= canvas.scale;
    for (y = shown.top; y < shown.bottom; y++) {
        const unsigned int *from = pixels + (y - whole.top) * width - whole.left;
        unsigned int *row = canvas.pixels + y * canvas.width;
        int is_corner = y < frame.top + radius || y >= frame.bottom - radius;

        for (x = shown.left; x < shown.right; x++) {
            unsigned int pixel = from[x], cover = strength, left;

            if (is_corner && (x < frame.left + radius || x >= frame.right - radius)) {
                cover = cover * cover_of(0.5f - distance_to(frame, radius, x, y)) >> 8;
            }
            if (cover < 256) { /* a dark copy has few steps, so the rest that is cut off decides here and there */
                static const unsigned char order[16] = {8, 136, 40, 168, 200, 72, 232, 104, 56, 184, 24, 152, 248, 120, 216, 88};
                unsigned int rest = order[(y & 3) * 4 + (x & 3)] * 0x10001u;

                pixel = (((pixel >> 8 & 0xFF00FF) * cover + rest) & 0xFF00FF00)
                        | (((pixel & 0xFF00FF) * cover + rest) >> 8 & 0xFF00FF);
            }
            left = 255 - (pixel >> 24);
            left += left >> 7;
            row[x] = (pixel & 0xFFFFFF)
                     + (((row[x] & 0xFF00FF) * left >> 8 & 0xFF00FF) | ((row[x] & 0x00FF00) * left >> 8 & 0x00FF00));
        }
    }
}

void draw_image(const struct image *image, struct area area, float radius, float share)
{
    struct box frame = pixels_of(area), whole = frame;
    int width = frame.right - frame.left, height = frame.bottom - frame.top;

    if (image == NULL || image->width == 0 || image->height == 0) {
        return;
    }
    if ((long long)width * image->height > (long long)height * image->width) {
        int needed = (int)((long long)width * image->height / image->width);

        whole.top -= (needed - height) / 2;
        whole.bottom = whole.top + needed;
    } else {
        int needed = (int)((long long)height * image->width / image->height);

        whole.left -= (needed - width) / 2;
        whole.right = whole.left + needed;
    }
    show_image(image, whole, frame, radius, share);
}

void draw_image_whole(const struct image *image, struct area area, float share)
{
    float scale;
    struct box box;

    if (image == NULL || image->width == 0 || image->height == 0) {
        return;
    }
    scale = SMALLER(area.w / image->width, area.h / image->height);
    box = pixels_of(centred(area, image->width * scale, image->height * scale));
    show_image(image, box, box, 0, share);
}

/* Icons ----------------------------------------------------------------------------------------------------------- */

#define KEPT_ICONS 256

static struct {
    int icon, size;
    unsigned char *cover;
} kept_icons[KEPT_ICONS];

static const unsigned char *icon_cover(int icon, int size)
{
    static int next;
    struct box box = {0, 0, 0, 0};
    const short *line = ui_icon_lines[icon];
    float points[2 * 200], scale = size / 24.0f;
    int i;

    for (i = 0; i < KEPT_ICONS; i++) {
        if (kept_icons[i].cover != NULL && kept_icons[i].icon == icon && kept_icons[i].size == size) {
            return kept_icons[i].cover;
        }
    }
    next = (next + 1) % KEPT_ICONS;
    free(kept_icons[next].cover);
    kept_icons[next].icon = icon;
    kept_icons[next].size = size;
    kept_icons[next].cover = calloc(size, size);
    if (kept_icons[next].cover == NULL) {
        return NULL;
    }
    box.right = box.bottom = size;
    for (; *line != 0; line += 1 + 2 * *line) {
        for (i = 0; i < 2 * SMALLER(*line, 200); i++) {
            points[i] = line[1 + i] / 100.0f * scale;
        }
        stroke(points, SMALLER(*line, 200), 0, LARGER(1.2f, 1.9f * scale), kept_icons[next].cover, size, box);
    }
    return kept_icons[next].cover;
}

void draw_icon(enum ui_icon icon, float x, float y, float size, colour of)
{
    int pixels = (int)(size * canvas.scale + 0.5f), px, py;
    struct box box, shown;
    const unsigned char *cover;

    if (canvas.pixels == NULL || icon <= ICON_NONE || icon >= ICON_COUNT || pixels < 4) {
        return;
    }
    box.left = (int)floorf(x * canvas.scale + 0.5f);
    box.top = (int)floorf(y * canvas.scale + 0.5f);
    box.right = box.left + pixels;
    box.bottom = box.top + pixels;
    shown = clipped(box);
    cover = icon_cover(icon, pixels);
    for (py = shown.top; cover != NULL && py < shown.bottom; py++) {
        for (px = shown.left; px < shown.right; px++) {
            unsigned int amount = cover[(py - box.top) * pixels + px - box.left];

            if (amount != 0) {
                put(&canvas.pixels[py * canvas.width + px], of, amount + (amount >> 7));
            }
        }
    }
}

void draw_icon_in(enum ui_icon icon, struct area area, float size, colour of)
{
    draw_icon(icon, area.x + (area.w - size) / 2, area.y + (area.h - size) / 2, size, of);
}

/* Texts ----------------------------------------------------------------------------------------------------------- */

#define KEPT_GLYPHS 4096 /* a power of two */
#define STEPS 4          /* places of a letter within a pixel */

struct glyph {
    unsigned int key; /* 0: empty */
    short left, top, width, height;
    unsigned char *cover;
};

static struct glyph glyphs[KEPT_GLYPHS];
static int glyph_count;
static stbtt_fontinfo faces[UI_FONT_FILES];
static float widest_digit[UI_FONT_FILES];
static int faces_ready;

/* What the bytes 0x80 to 0x9F of Windows 1252 stand for. */
static const unsigned short high_letters[32] = {
    0x20AC, 0, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0, 0x017D, 0,
    0, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014, 0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0, 0x017E, 0x0178,
};

static int letter_code(unsigned char letter)
{
    return letter >= 0x80 && letter < 0xA0 ? high_letters[letter - 0x80] : letter;
}

static const stbtt_fontinfo *face_of(enum font font)
{
    int i, digit, width, bearing;

    if (!faces_ready) {
        for (i = 0; i < UI_FONT_FILES; i++) {
            stbtt_InitFont(&faces[i], ui_font_files[i].bytes, 0);
            for (digit = '0'; digit <= '9'; digit++) {
                stbtt_GetCodepointHMetrics(&faces[i], digit, &width, &bearing);
                widest_digit[i] = LARGER(widest_digit[i], (float)width);
            }
        }
        faces_ready = 1;
    }
    return &faces[font];
}

static float letter_step(enum font font, float scale, const char *text, int is_tabular)
{
    const stbtt_fontinfo *face = face_of(font);
    int code = letter_code((unsigned char)*text), width, bearing;

    if (is_tabular && code >= '0' && code <= '9') {
        return widest_digit[font] * scale;
    }
    stbtt_GetCodepointHMetrics(face, code, &width, &bearing);
    if (text[1] != 0 && !is_tabular) {
        width += stbtt_GetCodepointKernAdvance(face, code, letter_code((unsigned char)text[1]));
    }
    return width * scale;
}

static float wide(enum font font, float size, const char *text, int length, int is_tabular)
{
    float scale = stbtt_ScaleForMappingEmToPixels(face_of(font), size), width = 0;
    int i;

    for (i = 0; i < length && text[i] != 0; i++) {
        width += letter_step(font, scale, text + i, is_tabular);
    }
    return width;
}

float text_wide(enum font font, float size, const char *text)
{
    return wide(font, size, text, 1 << 20, 0);
}

static struct glyph *glyph_of(enum font font, int size_pixels4, int code, int step)
{
    unsigned int key = 0x80000000u | (unsigned int)font << 27 | (unsigned int)(size_pixels4 & 0x7FF) << 16
                       | (unsigned int)(code & 0x3FFF) << 2 | step;
    unsigned int place = (key * 2654435761u >> 20) & (KEPT_GLYPHS - 1);
    float scale;
    int x0, y0, x1, y1, i;
    struct glyph *glyph;

    if (glyph_count > KEPT_GLYPHS * 3 / 4) {
        for (i = 0; i < KEPT_GLYPHS; i++) {
            free(glyphs[i].cover);
        }
        memset(glyphs, 0, sizeof(glyphs));
        glyph_count = 0;
    }
    while (glyphs[place].key != 0 && glyphs[place].key != key) {
        place = (place + 1) & (KEPT_GLYPHS - 1);
    }
    glyph = &glyphs[place];
    if (glyph->key == key) {
        return glyph;
    }
    glyph->key = key;
    glyph_count++;
    scale = stbtt_ScaleForMappingEmToPixels(face_of(font), size_pixels4 / 4.0f);
    stbtt_GetCodepointBitmapBoxSubpixel(face_of(font), code, scale, scale, step / (float)STEPS, 0, &x0, &y0, &x1, &y1);
    glyph->left = (short)x0;
    glyph->top = (short)y0;
    glyph->width = (short)(x1 - x0);
    glyph->height = (short)(y1 - y0);
    if (x1 > x0 && y1 > y0) {
        glyph->cover = malloc((x1 - x0) * (y1 - y0));
        if (glyph->cover != NULL) {
            stbtt_MakeCodepointBitmapSubpixel(face_of(font), glyph->cover, x1 - x0, y1 - y0, x1 - x0, scale, scale,
                                              step / (float)STEPS, 0, code);
        }
    }
    return glyph;
}

/* x in dp; base: the row of pixels the letters stand on. */
static void draw_letters(enum font font, float size, float x, int base, colour of, const char *text, int length,
                         int is_tabular)
{
    int size4 = (int)(size * canvas.scale * 4 + 0.5f), i, px, py;
    float scale = stbtt_ScaleForMappingEmToPixels(face_of(font), size * canvas.scale), place = x * canvas.scale;
    struct box clip = *clip_now();

    if (canvas.pixels == NULL) {
        return;
    }
    for (i = 0; i < length && text[i] != 0; i++) {
        int code = letter_code((unsigned char)text[i]);
        float step = letter_step(font, scale, text + i, is_tabular), here = place;
        struct glyph *glyph;
        int whole;

        if (is_tabular && code >= '0' && code <= '9') {
            int width, bearing;

            stbtt_GetCodepointHMetrics(face_of(font), code, &width, &bearing);
            here += (step - width * scale) / 2;
        }
        here += 0.5f / STEPS;
        whole = (int)floorf(here);
        glyph = glyph_of(font, size4, code, (int)((here - whole) * STEPS));
        whole += glyph->left;
        for (py = LARGER(0, clip.top - base - glyph->top);
             glyph->cover != NULL && py < SMALLER(glyph->height, clip.bottom - base - glyph->top); py++) {
            const unsigned char *from = glyph->cover + py * glyph->width;
            unsigned int *row = canvas.pixels + (base + glyph->top + py) * canvas.width + whole;

            for (px = LARGER(0, clip.left - whole); px < SMALLER(glyph->width, clip.right - whole); px++) {
                if (from[px] != 0) {
                    put(&row[px], of, from[px] + (from[px] >> 7));
                }
            }
        }
        place += step;
    }
}

/* Capital letters of both families are 0.7 of the size high; the middle of the line is the middle of those. */
static int base_row(float middle, float size)
{
    return (int)floorf((middle + size * 0.35f) * canvas.scale + 0.5f);
}

static float line_in(struct area area, enum font font, float size, colour of, int align, const char *text, int is_tabular)
{
    float width = wide(font, size, text, 1 << 20, is_tabular), x = area.x;
    int base = base_row(area.y + area.h / 2, size), length = (int)strlen(text);

    if (width > area.w + 0.5f) {
        float dots = text_wide(font, size, "\x85");

        while (length > 0 && wide(font, size, text, length, is_tabular) + dots > area.w) {
            length--;
        }
        while (length > 0 && text[length - 1] == ' ') {
            length--;
        }
        width = wide(font, size, text, length, is_tabular);
        draw_letters(font, size, x, base, of, text, length, is_tabular);
        draw_letters(font, size, x + width, base, of, "\x85", 1, 0);
        if (canvas.pixels != NULL) {
            if (cut_texts < 8) {
                snprintf(cut_text[cut_texts], sizeof(cut_text[0]), "%s", text);
            }
            cut_texts++;
        }
        return width + dots;
    }
    if (align == ALIGN_CENTRE) {
        x += (area.w - width) / 2;
    } else if (align == ALIGN_RIGHT) {
        x += area.w - width;
    }
    draw_letters(font, size, x, base, of, text, length, is_tabular);
    return width;
}

float text_in(struct area area, enum font font, float size, colour of, int align, const char *text)
{
    return line_in(area, font, size, of, align, text, 0);
}

float number_in(struct area area, enum font font, float size, colour of, int align, const char *text)
{
    return line_in(area, font, size, of, align, text, 1);
}

float text_at(float x, float y, enum font font, float size, colour of, const char *text)
{
    draw_letters(font, size, x, base_row(y + size * 0.6f, size), of, text, (int)strlen(text), 0);
    return text_wide(font, size, text);
}

float text_wrapped(struct area area, enum font font, float size, float line, colour of, const char *text)
{
    float y = area.y;

    while (*text != 0) {
        int length = 0, last = 0;

        for (;; length++) { /* as many whole words as fit */
            if (text[length] == 0 || text[length] == '\n' || text[length] == ' ') {
                if (wide(font, size, text, length, 0) > area.w && last > 0) {
                    break;
                }
                last = length;
                if (text[length] != ' ') {
                    break;
                }
            }
        }
        if (of != 0) {
            draw_letters(font, size, area.x, base_row(y + line / 2, size), of, text, last, 0);
        }
        y += line;
        text += last;
        if (*text == ' ' || *text == '\n') {
            text++;
        }
    }
    return y - area.y;
}
