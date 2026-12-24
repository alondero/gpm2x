/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00409670.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int saved_screen;
extern char mixed_picture[];
extern char shading[];
extern int draw_picture();
extern int palette_is_black();

void draw_see_through_picture(int picture, int x, int y, int width, int height, int pictures, int shade)
{
    int this_unread;
    int shade_rows[13];
    int a;
    int p;
    char *mixed_picture_n;
    unsigned char *saved_n;
    unsigned char *this_pictures;

    saved_n = (unsigned char *)saved_screen;
    this_pictures = (unsigned char *)pictures;
    mixed_picture_n = mixed_picture;
    shade_rows[0] = 0;
    shade_rows[1] = 0;
    shade_rows[2] = 0x100;
    shade_rows[3] = 0x400;
    shade_rows[4] = 0x500;
    shade_rows[5] = 0x600;
    shade_rows[6] = 0x700;
    shade_rows[7] = 0x800;
    shade_rows[8] = 0x900;
    shade_rows[9] = 0xc00;
    shade_rows[10] = 0xd00;
    shade_rows[11] = 0xe00;
    shade_rows[12] = 0xf00;
    this_unread = (int)&shade_rows[0];
    saved_n += y * 0x280 + x;
    this_pictures += height * width * picture;
    if (palette_is_black() != 0) {
        this_unread = (int)&shade_rows[6];
    }
    for (a = 0; a < height; a++) {
        for (p = 0; p < width; p++) {
            if (*this_pictures <= 6 && *this_pictures != 0) {
                *mixed_picture_n = shading[*saved_n + shade];
            }
            else {
                *mixed_picture_n = *this_pictures;
            }
            saved_n++;
            this_pictures++;
            mixed_picture_n++;
        }
        saved_n += 640;
        saved_n -= width;
    }
    draw_picture(0, x, y, width, height, (int)mixed_picture);
}
