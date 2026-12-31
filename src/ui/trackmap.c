/* See trackmap.h. */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../platform/mods.h"
#include "game.h"
#include "kit.h"
#include "trackmap.h"

#define TRACKS 20

static float smooth(const struct course_point *points, int count, int at, int is_closed, int is_y)
{
    float sum = 0;
    int k, used = 0;

    for (k = -6; k <= 6; k++) { /* the points are whole pixels, which makes steps of a slanted line */
        int i = at + k;

        if (is_closed) {
            i = (i % count + count) % count;
        } else if (i < 0 || i >= count) {
            continue;
        }
        sum += is_y ? points[i].y : points[i].x;
        used++;
    }
    return sum / used;
}

const struct track_map *track_map(int track)
{
    static struct track_map maps[TRACKS];
    static char is_read[TRACKS];
    static struct course from;
    struct track_map *map;
    char name[40];
    FILE *file;
    int i;

    if (track < 0 || track >= TRACKS) {
        track = 0;
    }
    map = &maps[track];
    if (is_read[track]) {
        return map;
    }
    is_read[track] = 1;
    snprintf(name, sizeof(name), "tracks\\file%d.trd", track + 1);
    file = fopen(mod_file(name), "rb");
    if (file == NULL) {
        return map;
    }
    memset(&from, 0, sizeof(from));
    if (fread(&from, 1, sizeof(from), file) > 100 && from.point_count > 20 && from.point_count <= 4000) {
        float right = 0, bottom = 0;

        map->count = from.point_count < MAP_POINTS ? from.point_count : MAP_POINTS;
        map->left = map->top = 9999;
        for (i = 0; i < map->count; i++) {
            int at = (int)((long long)i * from.point_count / map->count);
            float x = smooth(from.points, from.point_count, at, 1, 0), y = smooth(from.points, from.point_count, at, 1, 1);

            map->points[2 * i] = x;
            map->points[2 * i + 1] = y;
            map->left = x < map->left ? x : map->left;
            map->top = y < map->top ? y : map->top;
            right = x > right ? x : right;
            bottom = y > bottom ? y : bottom;
        }
        map->wide = right - map->left;
        map->high = bottom - map->top;
        if (from.pit_point_count > 4 && from.pit_point_count <= 500) {
            map->pit_count = from.pit_point_count < 80 ? from.pit_point_count : 80;
            for (i = 0; i < map->pit_count; i++) {
                int at = (int)((long long)i * (from.pit_point_count - 1) / (map->pit_count - 1));

                map->pit[2 * i] = smooth(from.pit_points, from.pit_point_count, at, 0, 0);
                map->pit[2 * i + 1] = smooth(from.pit_points, from.pit_point_count, at, 0, 1);
            }
        }
    }
    fclose(file);
    return map;
}

void map_place(const struct track_map *map, struct area area, float x, float y, float *out_x, float *out_y)
{
    float wide = map->wide > 1 ? map->wide : 1, high = map->high > 1 ? map->high : 1;
    float scale = area.w / wide < area.h / high ? area.w / wide : area.h / high;

    *out_x = area.x + (area.w - wide * scale) / 2 + (x - map->left) * scale;
    *out_y = area.y + (area.h - high * scale) / 2 + (y - map->top) * scale;
}

static void draw_line_inside(int track, struct area area, float width, colour of)
{
    const struct track_map *map = track_map(track);
    float points[MAP_POINTS * 2];
    int i;

    if (!canvas_is_drawing() || map->count == 0) {
        return;
    }
    for (i = 0; i < map->count; i++) {
        map_place(map, area, map->points[2 * i], map->points[2 * i + 1], &points[2 * i], &points[2 * i + 1]);
    }
    draw_path(points, map->count, 1, width, of);
}

void draw_track_line(int track, struct area area, float width, colour of)
{
    draw_line_inside(track, inset(area, width, width), width, of);
}

void draw_circuit(int track, struct area area, float width)
{
    const struct track_map *map = track_map(track);
    float points[80 * 2], x, y, next_x, next_y, length;
    struct area inside = inset(area, width, width);
    int i;

    if (!canvas_is_drawing() || map->count == 0) {
        return;
    }
    if (map->pit_count > 0) {
        for (i = 0; i < map->pit_count; i++) {
            map_place(map, inside, map->pit[2 * i], map->pit[2 * i + 1], &points[2 * i], &points[2 * i + 1]);
        }
        draw_path(points, map->pit_count, 0, width * 0.45f, 0xFF3A414E);
    }
    draw_line_inside(track, inside, width, 0xFF4A5261);
    draw_line_inside(track, inside, width * 0.62f, 0xFF20252E);
    map_place(map, inside, map->points[0], map->points[1], &x, &y);
    map_place(map, inside, map->points[4], map->points[5], &next_x, &next_y);
    length = sqrtf((next_x - x) * (next_x - x) + (next_y - y) * (next_y - y));
    if (length > 0) {
        float across_x = -(next_y - y) / length * width * 0.9f, across_y = (next_x - x) / length * width * 0.9f;

        line_between(x - across_x, y - across_y, x + across_x, y + across_y, 3, theme.text);
    }
}
