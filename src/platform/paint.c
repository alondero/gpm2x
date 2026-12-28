/* True colour over the 256 colours of the game. See paint.h. */
#include <stdlib.h>
#include <string.h>

#include "paint.h"

#define SURFACES 8
#define CONTEXTS 255 /* 0 is no mark */

struct surface {
    unsigned char *bits;
    int width, height; /* a row is width bytes */
    unsigned char *owner;  /* the context of a marked pixel, 0 for none */
    unsigned char *source; /* the byte of the picture it was drawn from */
    unsigned char *now;    /* the byte that stands in the framebuffer for it */
    unsigned char *saved_owner, *saved_source, *saved_now;
    unsigned char *area;
    int area_width, area_height, area_has;
    int marked; /* pixels with an owner */
};

static struct surface surfaces[SURFACES];
static int surface_count;
static struct context {
    int used;
    unsigned int colours[256];
} contexts[CONTEXTS + 1];

static struct surface *find(const unsigned char *bits)
{
    int i;

    for (i = 0; i < surface_count; i++) {
        if (surfaces[i].bits == bits) {
            return &surfaces[i];
        }
    }
    return NULL;
}

static unsigned char *three(int pixels)
{
    return calloc((size_t)pixels * 3, 1);
}

static int live(struct surface *s)
{
    if (s->owner == NULL) {
        int pixels = s->width * s->height;
        s->owner = three(pixels);
        if (s->owner == NULL) {
            return 0;
        }
        s->source = s->owner + pixels;
        s->now = s->source + pixels;
    }
    return 1;
}

static int saved(struct surface *s)
{
    if (s->saved_owner == NULL) {
        int pixels = s->width * s->height;
        s->saved_owner = three(pixels);
        if (s->saved_owner == NULL) {
            return 0;
        }
        s->saved_source = s->saved_owner + pixels;
        s->saved_now = s->saved_source + pixels;
    }
    return 1;
}

/* The part of a rectangle that lies on a surface of the given size. */
static int clip(int x, int y, int width, int height, int limit_width, int limit_height, int *x0, int *y0, int *x1,
                int *y1)
{
    if (width > limit_width) {
        width = limit_width;
    }
    if (height > limit_height) {
        height = limit_height;
    }
    *x0 = x < 0 ? 0 : x;
    *y0 = y < 0 ? 0 : y;
    *x1 = x + width > limit_width ? limit_width : x + width;
    *y1 = y + height > limit_height ? limit_height : y + height;
    return *x1 > *x0 && *y1 > *y0;
}

int paint_any(void)
{
    return surface_count;
}

int paint_open_size(unsigned char *bits, int width, int height)
{
    struct surface *s = find(bits);

    if (bits == NULL || width <= 0 || height <= 0) {
        return 0;
    }
    if (s != NULL) {
        return 1;
    }
    if (surface_count == SURFACES) {
        return 0;
    }
    memset(&surfaces[surface_count], 0, sizeof(surfaces[0]));
    surfaces[surface_count].bits = bits;
    surfaces[surface_count].width = width;
    surfaces[surface_count].height = height;
    surface_count++;
    return 1;
}

int paint_open(unsigned char *bits)
{
    return paint_open_size(bits, PAINT_WIDTH, PAINT_HEIGHT);
}

void paint_close(unsigned char *bits)
{
    struct surface *s = find(bits);
    int at = (int)(s - surfaces);

    if (s == NULL) {
        return;
    }
    free(s->owner);
    free(s->saved_owner);
    free(s->area);
    surfaces[at] = surfaces[surface_count - 1];
    memset(&surfaces[surface_count - 1], 0, sizeof(surfaces[0]));
    surface_count--;
}

unsigned int paint_colour(int red, int green, int blue)
{
    return (unsigned int)(((red & 0xff) << 16) | ((green & 0xff) << 8) | (blue & 0xff));
}

int paint_context_open(const unsigned int *colours)
{
    int i;

    if (colours == NULL) {
        return 0;
    }
    for (i = 1; i <= CONTEXTS; i++) {
        if (!contexts[i].used) {
            contexts[i].used = 1;
            memcpy(contexts[i].colours, colours, sizeof(contexts[i].colours));
            return i;
        }
    }
    return 0;
}

void paint_context_set(int context, const unsigned int *colours)
{
    if (context >= 1 && context <= CONTEXTS && contexts[context].used && colours != NULL) {
        memcpy(contexts[context].colours, colours, sizeof(contexts[context].colours));
    }
}

void paint_context_close(int context)
{
    if (context >= 1 && context <= CONTEXTS) {
        contexts[context].used = 0;
    }
}

void paint_mark(unsigned char *bits, int x, int y, int width, int height, int context, const unsigned char *picture,
                int stride)
{
    struct surface *s = find(bits);
    int x0, y0, x1, y1, row, col;

    if (s == NULL || picture == NULL) {
        return;
    }
    if (context != 0 && !contexts[context].used) {
        return;
    }
    if (context != 0 ? !live(s) : s->owner == NULL) {
        return;
    }
    if (!clip(x, y, width, height, s->width, s->height, &x0, &y0, &x1, &y1)) {
        return;
    }
    for (row = y0; row < y1; row++) {
        const unsigned char *from = picture + (size_t)(row - y) * stride + (x0 - x);
        int p = row * s->width + x0;

        for (col = x0; col < x1; col++, p++, from++) {
            if (*from == 0) {
                continue; /* the picture leaves this pixel alone */
            }
            if (context != 0) {
                if (s->owner[p] == 0) {
                    s->marked++;
                }
                s->owner[p] = (unsigned char)context;
                s->source[p] = *from;
                s->now[p] = bits[p];
            } else if (s->owner[p] != 0) {
                s->owner[p] = 0;
                s->marked--;
            }
        }
    }
}

void paint_clear(unsigned char *bits, int x, int y, int width, int height)
{
    struct surface *s = find(bits);
    int x0, y0, x1, y1, row, col;

    if (s == NULL || s->owner == NULL || !clip(x, y, width, height, s->width, s->height, &x0, &y0, &x1, &y1)) {
        return;
    }
    for (row = y0; row < y1; row++) {
        int p = row * s->width + x0;

        for (col = x0; col < x1; col++, p++) {
            if (s->owner[p] != 0) {
                s->owner[p] = 0;
                s->marked--;
            }
        }
    }
}

void paint_drawn(unsigned char *bits, int x, int y, int width, int height, int context, const unsigned char *picture,
                 int stride, const unsigned char *mask, int step, int transparent)
{
    struct surface *s = find(bits);
    int x0, y0, x1, y1, row, col;

    if (s == NULL || picture == NULL || step < 1 || stride < 1
        || !clip(x, y, width, height, s->width, s->height, &x0, &y0, &x1, &y1)) {
        return;
    }
    if (context != 0 && !contexts[context].used) {
        context = 0;
    }
    if (context != 0 ? !live(s) : s->owner == NULL) {
        return;
    }
    for (row = y0; row < y1; row++) {
        const unsigned char *from = picture + (size_t)((row - y) / step) * stride;
        const unsigned char *marks = mask != NULL ? mask + (size_t)((row - y) / step) * stride : NULL;
        int p = row * s->width + x0;

        for (col = x0; col < x1; col++, p++) {
            int at = (col - x) / step;

            if (from[at] == 0 && transparent) {
                continue; /* the picture left this pixel alone */
            }
            if (context != 0 && (marks == NULL || marks[at] != 0)) {
                if (s->owner[p] == 0) {
                    s->marked++;
                }
                s->owner[p] = (unsigned char)context;
                s->source[p] = from[at];
                s->now[p] = bits[p];
            } else if (s->owner[p] != 0) {
                s->owner[p] = 0;
                s->marked--;
            }
        }
    }
}

void paint_drawn_group(unsigned char *bits, int x, int y, int width, int height, int context,
                       const unsigned char *picture, int stride, const unsigned char *groups, int group, int step,
                       int transparent, int clear)
{
    struct surface *s = find(bits);
    int x0, y0, x1, y1, row, col;

    if (s == NULL || picture == NULL || groups == NULL || step < 1 || stride < 1
        || !clip(x, y, width, height, s->width, s->height, &x0, &y0, &x1, &y1)) {
        return;
    }
    if (context != 0 && !contexts[context].used) {
        context = 0;
    }
    if (context != 0 ? !live(s) : s->owner == NULL) {
        return;
    }
    for (row = y0; row < y1; row++) {
        const unsigned char *from = picture + (size_t)((row - y) / step) * stride;
        const unsigned char *parts = groups + (size_t)((row - y) / step) * stride;
        int p = row * s->width + x0;

        for (col = x0; col < x1; col++, p++) {
            int at = (col - x) / step;

            if (from[at] == 0 && transparent) {
                continue; /* the picture left this pixel alone */
            }
            if (context != 0 && parts[at] == group + 1) {
                if (s->owner[p] == 0) {
                    s->marked++;
                }
                s->owner[p] = (unsigned char)context;
                s->source[p] = from[at];
                s->now[p] = bits[p];
            } else if (clear && s->owner[p] != 0) {
                s->owner[p] = 0;
                s->marked--;
            }
        }
    }
}

void paint_drawn_by(unsigned char *bits, int x, int y, int width, int height, const unsigned char *owners,
                    const unsigned char *picture, int stride)
{
    struct surface *s = find(bits);
    int x0, y0, x1, y1, row, col;

    if (s == NULL || picture == NULL || owners == NULL || stride < 1
        || !clip(x, y, width, height, s->width, s->height, &x0, &y0, &x1, &y1) || !live(s)) {
        return;
    }
    for (row = y0; row < y1; row++) {
        const unsigned char *from = picture + (size_t)(row - y) * stride + (x0 - x);
        const unsigned char *who = owners + (size_t)(row - y) * stride + (x0 - x);
        int p = row * s->width + x0;

        for (col = x0; col < x1; col++, p++, from++, who++) {
            int context = *who;

            if (context != 0 && !contexts[context].used) {
                context = 0;
            }
            if (context != 0) {
                if (s->owner[p] == 0) {
                    s->marked++;
                }
                s->owner[p] = (unsigned char)context;
                s->source[p] = *from;
                s->now[p] = bits[p];
            } else if (s->owner[p] != 0) {
                s->owner[p] = 0;
                s->marked--;
            }
        }
    }
}

void paint_forget(const unsigned char *bits, const unsigned char *at)
{
    struct surface *s = find(bits);
    size_t p;

    if (s == NULL || s->owner == NULL || at < bits || at >= bits + (size_t)s->width * (size_t)s->height) {
        return;
    }
    p = (size_t)(at - bits);
    if (s->owner[p] != 0) {
        s->owner[p] = 0;
        s->marked--;
    }
}
void paint_fill(unsigned char *bits, int x, int y, int width, int height, int context, unsigned char byte)
{
    struct surface *s = find(bits);
    int x0, y0, x1, y1, row, col;

    if (s == NULL || context < 1 || context > CONTEXTS || !contexts[context].used
        || !clip(x, y, width, height, s->width, s->height, &x0, &y0, &x1, &y1)) {
        return;
    }
    if (!live(s)) {
        return;
    }
    for (row = y0; row < y1; row++) {
        int p = row * s->width + x0;

        for (col = x0; col < x1; col++, p++) {
            if (s->owner[p] == 0) {
                s->marked++;
            }
            s->owner[p] = (unsigned char)context;
            s->source[p] = byte;
            s->now[p] = bits[p];
        }
    }
}

/* Puts the marks of an area into the three arrays of the area, which hold its own places, or takes them back. */
static void copy_marks(struct surface *s, unsigned char *owner, unsigned char *source, unsigned char *now, int x, int y,
                       int width, int height, int stride, int put)
{
    int x0, y0, x1, y1, row, col;

    if (!clip(x, y, width, height, s->width, s->height, &x0, &y0, &x1, &y1)) {
        return;
    }
    for (row = y0; row < y1; row++) {
        int p = row * s->width + x0;
        int q = (row - y) * stride + (x0 - x);

        for (col = x0; col < x1; col++, p++, q++) {
            if (put) {
                owner[q] = s->owner[p];
                source[q] = s->source[p];
                now[q] = s->now[p];
            } else {
                /* The pixels that come back are those that were saved, so their marks are those that were saved, even
                 * where the same context drew another byte of its picture over them in between. */
                s->marked += (owner[q] != 0) - (s->owner[p] != 0);
                s->owner[p] = owner[q];
                s->source[p] = source[q];
                s->now[p] = now[q];
            }
        }
    }
}

/* Puts the marks of a rectangle into the three arrays beside saved_screen, which are as large as the framebuffer
 * and hold the same places as it, or takes them back from there. */
static void copy_screen_marks(struct surface *s, unsigned char *owner, unsigned char *source, unsigned char *now, int x,
                              int y, int width, int height, int put)
{
    int x0, y0, x1, y1, row, col;

    if (!clip(x, y, width, height, s->width, s->height, &x0, &y0, &x1, &y1)) {
        return;
    }
    for (row = y0; row < y1; row++) {
        int p = row * s->width + x0;

        for (col = x0; col < x1; col++, p++) {
            if (put) {
                owner[p] = s->owner[p];
                source[p] = s->source[p];
                now[p] = s->now[p];
            } else {
                s->marked += (owner[p] != 0) - (s->owner[p] != 0);
                s->owner[p] = owner[p];
                s->source[p] = source[p];
                s->now[p] = now[p];
            }
        }
    }
}

void paint_save(unsigned char *bits, int x, int y, int width, int height)
{
    struct surface *s = find(bits);

    if (s == NULL || s->owner == NULL || !saved(s)) {
        return;
    }
    copy_screen_marks(s, s->saved_owner, s->saved_source, s->saved_now, x, y, width, height, 1);
}

void paint_restore(unsigned char *bits, int x, int y, int width, int height)
{
    struct surface *s = find(bits);

    if (s == NULL || s->owner == NULL) {
        return;
    }
    if (s->saved_owner == NULL) { /* nothing was marked when the screen was saved */
        paint_clear(bits, x, y, width, height);
        return;
    }
    copy_screen_marks(s, s->saved_owner, s->saved_source, s->saved_now, x, y, width, height, 0);
}

void paint_save_area(unsigned char *bits, int x, int y, int width, int height)
{
    struct surface *s = find(bits);
    int x0, y0, x1, y1;

    if (s == NULL) {
        return;
    }
    free(s->area);
    s->area = NULL;
    s->area_has = 0;
    s->area_width = s->area_height = 0;
    if (s->owner == NULL || !clip(x, y, width, height, s->width, s->height, &x0, &y0, &x1, &y1)) {
        return;
    }
    s->area = three((x1 - x0) * (y1 - y0));
    if (s->area == NULL) {
        return;
    }
    s->area_width = x1 - x0;
    s->area_height = y1 - y0;
    s->area_has = 1;
    copy_marks(s, s->area, s->area + (size_t)s->area_width * s->area_height, s->area + (size_t)s->area_width * s->area_height * 2,
               x0, y0, s->area_width, s->area_height, s->area_width, 1);
}

void paint_restore_area(unsigned char *bits, int x, int y, int width, int height)
{
    struct surface *s = find(bits);

    if (s == NULL || s->owner == NULL) {
        return;
    }
    if (!s->area_has) { /* nothing was marked when the area was saved */
        paint_clear(bits, x, y, width, height);
        return;
    }
    /* The area may be put back somewhere else, but it is as large as it was; copy_marks leaves out the part that
     * does not lie on the surface, and counts into the area from (x, y). */
    if (width > s->area_width) {
        width = s->area_width;
    }
    if (height > s->area_height) {
        height = s->area_height;
    }
    copy_marks(s, s->area, s->area + (size_t)s->area_width * s->area_height, s->area + (size_t)s->area_width * s->area_height * 2,
               x, y, width, height, s->area_width, 0);
}

void paint_discard_area(unsigned char *bits)
{
    struct surface *s = find(bits);

    if (s != NULL) {
        free(s->area);
        s->area = NULL;
        s->area_has = 0;
        s->area_width = s->area_height = 0;
    }
}

int paint_has(const unsigned char *bits)
{
    const struct surface *s = find(bits);

    return s != NULL && s->marked > 0;
}

int paint_present(const unsigned char *bits, unsigned int *target, int target_width, int target_height, int x, int y,
                  int width, int height, int source_x, int source_y, int source_width, int source_height)
{
    struct surface *s = find(bits);
    int x0, y0, x1, y1, row, col, count = 0;

    if (s == NULL || s->owner == NULL || s->marked <= 0 || target == NULL || width <= 0 || height <= 0
        || source_width <= 0 || source_height <= 0) {
        return 0;
    }
    if (!clip(x, y, width, height, target_width, target_height, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    for (row = y0; row < y1; row++) {
        unsigned int *out = target + (size_t)row * target_width;
        /* A picture that was stretched shows each of its pixels where the stretch put it. */
        int from_y = source_y + (row - y) * source_height / height;

        if (from_y < 0 || from_y >= s->height) {
            continue;
        }
        for (col = x0; col < x1; col++) {
            int from_x = source_x + (col - x) * source_width / width;
            int p;

            if (from_x < 0 || from_x >= s->width) {
                continue;
            }
            p = from_y * s->width + from_x;
            if (s->owner[p] != 0 && contexts[s->owner[p]].used && s->now[p] == bits[p]) {
                out[col] = contexts[s->owner[p]].colours[s->source[p]];
                count++;
            }
        }
    }
    return count;
}
