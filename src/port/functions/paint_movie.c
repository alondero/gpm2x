/* Replaces src/game/functions/paint_movie.c.
 *
 * Changed: tells src/port/livery.c that the picture of the movie is shown again, so that a movie of a race message
 * is shown in the colours the player chose for the liveries of its cars.
 */
#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#define WinGStretchBlt WinGStretchBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#undef WinGStretchBlt
#include "../livery.h"

extern int movie_dc;
extern int movie_screen_x;
extern char movie_flags;
extern int movie_screen_y;
extern int movie_width;
extern int movie_height;
extern int movie_frame;
extern unsigned int movie_picture;
extern unsigned int window_dc;
extern int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

void paint_movie(void)
{
    livery_movie_repaint((unsigned char *)movie_picture, movie_width, movie_height);
    if (palette != 0) {
        use_palette(movie_dc, palette, 0);
    }
    if ((movie_flags & 1) == 1) {
        WinGStretchBlt(window_dc, movie_screen_x, movie_screen_y, movie_width * 2, movie_height * 2,
            movie_dc, 0, 0, movie_width, movie_height);
    }
    else {
        if ((movie_flags & 2) == 2) {
            WinGStretchBlt(window_dc, 0, 0, 0x280, 0x1cc, movie_dc, 0, 0, movie_width, movie_height);
        }
        else {
            WinGBitBlt(window_dc, movie_screen_x, movie_screen_y, movie_width, movie_height, movie_dc, 0, 0);
        }
    }
}