/* The icons on the buttons of the game, drawn anew as shapes instead of pixels.
 *
 * icon_art.h has the shapes. icon_pictures.c says which picture of the original each of them stands for: by a hash of
 * the picture, so that the picture of a mod or of another language stays as it is. hud.c puts icons on the screen.
 * Nothing here needs Windows or the game, and tests/test_icons.py builds it for the computer itself.
 */
#ifndef GPM2X_ICONS_H
#define GPM2X_ICONS_H

enum icon {
#define ICON(name, shape) ICON_##name,
#include "icon_art.h"
#undef ICON
    ICON_COUNT
};

/* What lies behind an icon. */
enum icon_plate {
    ICON_PLATE_BUTTON, /* dark glass: the gold buttons */
    ICON_PLATE_TOOL,   /* a light tile: the bar below the menu */
    ICON_PLATE_MENU,   /* nothing: the small pictures in the menus of that bar */
    ICON_PLATE_SKY,    /* the weather */
    ICON_PLATE_PAGE,   /* the page as it is beside the symbol: for symbols that are part of a page */
    ICON_PLATE_NONE,
    ICON_PLATE_TEXT    /* nothing, and shown without OPTION_MODERN_ICONS as well: a star in a text */
};

struct icon_picture {
    unsigned hash;         /* icon_hash() of the original picture */
    short size;            /* width * height of that picture, against a chance match */
    unsigned char icon;    /* enum icon */
    unsigned char plate;   /* enum icon_plate */
    unsigned char pressed;
    const char *label;     /* the word in the original picture, or "" */
};

/* A symbol that is painted into the picture of a whole page. The hash is that of the pixels in the rectangle. */
struct icon_place {
    unsigned hash;
    short x, y, width, height;
    unsigned char icon; /* ICON_COUNT: only remains of a symbol, to be hidden */
    signed char aside; /* the clean page begins so many pixels to the right... */
    signed char rows;  /* ...or, if aside is 0, so many rows above and below the rectangle are clean */
};

unsigned icon_hash(const unsigned char *pixels, int count);

/* What replaces this picture of 8-bit pixels, or NULL if it is no picture of the original's buttons. */
const struct icon_picture *icon_find(const unsigned char *pixels, int width, int height);

/* The symbols that are painted into pages of 640 pixels a row. */
const struct icon_place *icon_places(int *count);

/* Whether the page has the symbol of the original at that place. */
int icon_is_at(const struct icon_place *place, const unsigned char *page);

/* Draws an icon as large as fits into width x height, in the middle. The result has 32 bits for each pixel, alpha on top,
 * with the colours already multiplied by alpha. Returns 0 if there is no memory.
 */
int icon_draw(enum icon icon, int width, int height, unsigned *pixels);

#endif
