/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* One colour of a palette as Windows keeps it for a picture: RGBQUAD. */
#ifndef COLOUR_H
#define COLOUR_H

struct colour {
    unsigned char blue;                 /* +0x00 */
    unsigned char green;                /* +0x01 */
    unsigned char red;                  /* +0x02 */
    unsigned char reserved;             /* +0x03 always 0 */
};

#endif
