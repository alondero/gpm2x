/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ed860.

extern int movie_x;
extern int movie_y;
extern int copy_movie_pixels(int, int, char *, short);
extern int repeat_movie_pixel(int, int, char, short);

void draw_movie_line_changes(int pixels)
{
    short change_count;
    unsigned char run_2;
    char count_2;
    short *pixels_7;
    int x;
    int y;
    char *pixels_2;

    pixels_7 = (short *)pixels;
    pixels_2 = (char *)pixels_7 + 4;
    x = 0;
    y = 0;
    y = *pixels_7 + movie_y;
    pixels_7++;
    change_count = *pixels_7;
    while (--change_count >= 0 && x < 0x280) {
        x = movie_x;
        run_2 = *pixels_2;
        pixels_2++;
        while (run_2 > 0 && x < 0x280) {
            x += *(unsigned char *)pixels_2;
            pixels_2++;
            count_2 = *pixels_2;
            pixels_2++;
            if (count_2 < 0) {
                count_2 = -count_2;
                repeat_movie_pixel(x, y, *pixels_2++, count_2);
                x += count_2;
                run_2 = run_2 - 1;
            }
            else {
                copy_movie_pixels(x, y, pixels_2, count_2);
                pixels_2 += count_2;
                x += count_2;
                run_2--;
            }
        }
        y++;
    }
}
