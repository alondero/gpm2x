/* What the modern interface draws with: shapes with smooth edges, texts, icons and pictures, in memory.
 *
 * All places and sizes are in units of the design ("dp"). canvas_begin says how many pixels one of them has, so a screen
 * is laid out once and is sharp in any window. Colours are 0xAARRGGBB; texts are bytes of Windows 1252, as in the game.
 */
#ifndef GPM2X_UI_CANVAS_H
#define GPM2X_UI_CANVAS_H

#include "ui_assets.h"

typedef unsigned int colour;

struct area {
    float x, y, w, h;
};

enum font {              /* in the order of the files in assets/fonts */
    FONT_BODY_MEDIUM,    /* Barlow-Medium */
    FONT_BODY,           /* Barlow-Regular */
    FONT_BODY_BOLD,      /* Barlow-SemiBold */
    FONT_DISPLAY,        /* BarlowCondensed-BoldItalic: the large words of a page */
    FONT_NARROW,         /* BarlowCondensed-Medium */
    FONT_NARROW_BOLD     /* BarlowCondensed-SemiBold: headings and numbers */
};

enum { ALIGN_LEFT, ALIGN_CENTRE, ALIGN_RIGHT };

/* A picture of 0xAARRGGBB pixels. serial is never the same for two contents; the scaled copies are kept by it. */
struct image {
    int width, height, serial;
    unsigned int *pixels;
};

/* pixels NULL: nothing is drawn, but texts are measured. The pass that only looks at the mouse works like that. */
void canvas_begin(unsigned int *pixels, int width, int height, float scale);
int canvas_is_drawing(void);
float canvas_scale(void);

struct area area_of(float x, float y, float w, float h);
struct area inset(struct area area, float x, float y);
struct area cut_top(struct area *area, float h);     /* takes a strip off and returns it */
struct area cut_bottom(struct area *area, float h);
struct area cut_left(struct area *area, float w);
struct area cut_right(struct area *area, float w);
struct area column(struct area area, int index, int count, float gap);
struct area row_of(struct area area, int index, float height, float gap);
struct area centred(struct area area, float w, float h);

colour fade(colour of, float share);                 /* the same colour, share as opaque */
colour blend(colour under, colour over, float share);
int is_light(colour of);

void clip_push(struct area area);                    /* only inside this and what was there before */
void clip_pop(void);

void fill(struct area area, colour of);
void fill_round(struct area area, float radius, colour of);
void fill_gradient(struct area area, colour top, colour bottom);
void fill_gradient_across(struct area area, colour left, colour right);
void fill_slanted(struct area area, float slant, colour of); /* the top edge is moved to the right */
void frame_round(struct area area, float radius, float line, colour of);
void shadow(struct area area, float radius, float reach, float share);
void line_between(float x0, float y0, float x1, float y1, float width, colour of);
void draw_path(const float *points, int count, int is_closed, float width, colour of); /* x and y in turn */
void fill_path(const float *points, int count, colour of);
void fill_circle(float x, float y, float radius, colour of);
void draw_ring(float x, float y, float radius, float width, float from, float to, colour of); /* turns, 0 at the top */
void draw_image(const struct image *image, struct area area, float radius, float share); /* fills area; what does not fit is cut off */
void draw_image_whole(const struct image *image, struct area area, float share);         /* as large as fits, centred */
void draw_icon(enum ui_icon icon, float x, float y, float size, colour of);              /* x, y: upper left */
void draw_icon_in(enum ui_icon icon, struct area area, float size, colour of);           /* centred */

float text_wide(enum font font, float size, const char *text);
/* On one line in the area, in the middle of its height; a text that is too long ends in dots. Returns its width. */
float text_in(struct area area, enum font font, float size, colour of, int align, const char *text);
/* The same with digits that are all equally wide, for columns. */
float number_in(struct area area, enum font font, float size, colour of, int align, const char *text);
float text_at(float x, float y, enum font font, float size, colour of, const char *text); /* y: top of the line */
/* In as many lines as it takes; returns the height. With of 0 it only measures. */
float text_wrapped(struct area area, enum font font, float size, float line, colour of, const char *text);

int canvas_cut_texts(void);                          /* texts that got dots since canvas_begin, for the tests */
const char *canvas_cut_text(int number);

#endif
