/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The first 128 bytes of an animation file (FLI or FLC, the formats of Autodesk Animator) and two members of the
 * game behind them, at virtual address 0x005b03f0.
 *
 * open_movie (0x004edbb0) reads the 128 bytes and turns the speed of either format into the same unit.
 */
#ifndef MOVIE_H
#define MOVIE_H

#define MOVIE_FLI 0xaf11
#define MOVIE_FLC 0xaf12

struct movie_header {
    int size;                           /* +0x00 of the file */
    unsigned short type;                /* +0x04 MOVIE_ number */
    unsigned short frames;              /* +0x06 */
    unsigned short width;               /* +0x08 */
    unsigned short height;              /* +0x0a */
    unsigned short depth;               /* +0x0c bits of a pixel */
    unsigned short flags;               /* +0x0e */
    int speed;                          /* +0x10 */
    char unknown_14[60];                /* +0x14 */
    int first_frame;                    /* +0x50 place in the file */
    int second_frame;                   /* +0x54 skip_first_movie_frame works it out */
    char unknown_58[44];                /* +0x58 */
    char *name;                         /* +0x84 */
};

/* In front of every frame. */
struct movie_frame {
    int size;                           /* +0x00 with this header */
    unsigned short type;                /* +0x04 0xf1fa */
    unsigned short chunks;              /* +0x06 */
    char unknown_08[8];                 /* +0x08 */
};

#endif
