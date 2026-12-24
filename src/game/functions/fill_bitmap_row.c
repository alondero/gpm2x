/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00402f30.



extern int unused_0;

void fill_bitmap_row(int *bitmap, int screen, int row, int colour)
{
    int visible_width;
    char *colour_k;
    int b;
    int rows;
    int stride;

    stride = 0x280;
    visible_width = 0x27e;
    rows = bitmap[2];
    if (rows > 0) {
        colour_k = (char *)((rows - 1 - row) * stride + screen);
    } else {
        colour_k = (char *)(row * stride + screen);
    }
    for (b = 0; visible_width > b; b++) {
        *colour_k = (char *)(char)colour;
        colour_k++;
    }
}
