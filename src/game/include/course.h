/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The course of the track in use: one .trk file of 0xf63e bytes at virtual address 0x006811a0.
 *
 * FUN_00489800 loads it. The developers' Track Edit page builds it from a coloured line on the track
 * picture (FUN_005242b0, FUN_005244d0). cars[].track_position is twice an index in points.
 */
#ifndef COURSE_H
#define COURSE_H

struct course_point {
    short x;                            /* +0x00 pixels on the track picture */
    short y;                            /* +0x02 */
    short heading;                      /* +0x04 copied to cars[].heading */
    short marker;                       /* +0x06 colour of the line, 0x71 to 0x73, or 0 */
    short speed;                        /* +0x08 the speed cars aim for (FUN_00523930) */
    short is_visible;                   /* +0x0a 0 or 1; "Vis: L->R" of Track Edit copies it, colour 0x75 switches it */
    short unknown_0c;                   /* +0x0c no code uses it */
};

struct course {
    short point_count;                  /* +0x0000 */
    struct course_point points[4000];   /* +0x0002 */
    int pit_point_count;                /* +0xdac2 */
    int pit_entry;                      /* +0xdac6 index in points */
    struct course_point pit_points[500]; /* +0xdaca */
    short pit_places[14];               /* +0xf622 index in pit_points, by team */
};

extern struct course course;

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int course_padding_0, course_padding_1, course_padding_2, course_padding_3, course_padding_4,
    course_padding_5, course_padding_6, course_padding_7, course_padding_8, course_padding_9,
    course_padding_10, course_padding_11, course_padding_12, course_padding_13;

#endif
