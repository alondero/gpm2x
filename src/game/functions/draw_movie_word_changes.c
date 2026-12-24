/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ed9a0.

extern int movie_x;
extern int movie_width;
extern int movie_y;
extern int set_movie_pixel();
extern int copy_movie_pixels();
extern int repeat_movie_pair(int, int, short, int);

void draw_movie_word_changes(int pixels)
{
    int y_2;
    int x;
    int y;
    int x_2;
    unsigned char *pixels_2;
    short the_words;
    int the_count;
    short *the_pixels;

    y_2 = movie_width + movie_x - 1;
    pixels_2 = (unsigned char *)pixels;
    the_words = *(short *)pixels_2;
    pixels_2 += 2;
    y = movie_y;
    goto LAB_004ed9e6;
LAB_004ed9d9:
    ;
    y -= (short)x_2;
LAB_004ed9e6:
    ;
    *(short *)&x_2 = *(short *)pixels_2;
    pixels_2 += 2;
    if ((short)x_2 >= 0) {
    }
    else {
        if (((unsigned short)x_2 & 0x4000) != 0) {
            goto LAB_004ed9d9;
        }
        set_movie_pixel((short)x_2, y_2, y);
        *(short *)&x_2 = *(short *)pixels_2;
        pixels_2 += 2;
        if ((short)x_2 == 0) {
            y++;
            the_words--;
            if (the_words > 0) {
                goto LAB_004ed9e6;
            }
            goto LAB_004edb50;
        }
    }
    x = movie_x;
LAB_004eda6f:
    ;
    x += *pixels_2;
    pixels_2++;
    the_count = (char)*pixels_2;
    pixels_2++;
    if ((the_count += the_count) >= 0) {
        copy_movie_pixels(x, y, pixels_2, the_count);
        x += the_count;
        pixels_2 += the_count;
        (*(short *)&x_2)--;
        if ((short)x_2 != 0) {
            goto LAB_004eda6f;
        }
        y++;
        the_words--;
        if (the_words > 0) {
            goto LAB_004ed9e6;
        }
    }
    else {
        the_count = -the_count;
        the_pixels = (short *)pixels_2;
        pixels_2 += 2;
        repeat_movie_pair(x, y, *the_pixels, the_count >> 1);
        x += the_count;
        (*(short *)&x_2)--;
        if ((short)x_2 != 0) {
            goto LAB_004eda6f;
        }
        y++;
        the_words--;
        if (the_words > 0) {
            goto LAB_004ed9e6;
        }
    }
LAB_004edb50:
    ;
    return;
}
