/* The circuits as lines, from the points that the cars of the game drive along (tracks\file*.trd). */
#ifndef GPM2X_UI_TRACKMAP_H
#define GPM2X_UI_TRACKMAP_H

#include "canvas.h"

#define MAP_POINTS 400

struct track_map {
    int count, pit_count;                 /* 0: the file is not there */
    float left, top, wide, high;          /* of the points, in the pixels of the track picture */
    float points[MAP_POINTS * 2], pit[80 * 2];
};

const struct track_map *track_map(int track); /* place in tracks */
/* Where a place on the track picture lies when the map fills the area as far as its shape allows. */
void map_place(const struct track_map *map, struct area area, float x, float y, float *out_x, float *out_y);
void draw_track_line(int track, struct area area, float width, colour of);  /* the line only */
void draw_circuit(int track, struct area area, float width);              /* asphalt, pit lane and start */

#endif
