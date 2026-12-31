/* Pictures of the player's copy of the game (or of a mod) as the modern interface shows them.
 * All of them are read once and kept; NULL when the file is not there. */
#ifndef GPM2X_UI_ART_H
#define GPM2X_UI_ART_H

#include "canvas.h"

const struct image *art_picture(const char *name);  /* a PCX file, or what takes its place */
const struct image *art_mood(const char *name);     /* the same, very soft: what lies behind a page */
const struct image *art_logo(int logo);             /* teams[].logo */
const struct image *art_flag(int country);
const struct image *art_portrait(int driver);       /* index in drivers; NULL for a driver without a photograph */

/* As parts of a page */
void draw_logo(int team, struct area area);          /* on a light tile */
void draw_logo_number(int logo, struct area area);
void draw_flag_of(int country, float x, float y, float height);
void draw_portrait(int driver, struct area area, float radius);
void draw_backdrop(const char *name, struct area area, float share); /* a photograph that a text can stand on */

#endif
