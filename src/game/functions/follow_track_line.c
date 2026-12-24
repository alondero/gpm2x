/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0048aa60.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern short follow_colour;
extern short track_path_points;
extern short *track_write_point;
extern unsigned int saved_screen;
extern unsigned int framebuffer;
int refresh_area(int x, int y, int width, int height);

#define CELL_OK(v) ((((v) >= 0x60) && ((v) <= 0x6d)) || (((v) == 0x70) || (((v) == 0x71) || (((v) == 0x72) || ((v) == 0x73)))))

void follow_track_line(unsigned int x, unsigned int y)
{
    int pixel;

    if (!((((x < 400) && (2 < x)) && (2 < y)) && (y < 400))) {
    }
    else {
        pixel = y * 0x280 + x;
        follow_colour = (unsigned short)*(unsigned char *)(pixel + saved_screen);
        if ((CELL_OK(follow_colour) ? 1 : 0)) {
            *(unsigned char *)(pixel + saved_screen) = 0x10;
            *(unsigned char *)(pixel + framebuffer) = 0xff;
            refresh_area(x, y, x + 2, y + 2);
            *track_write_point = (unsigned short)x;
            track_write_point = track_write_point + 1;
            *track_write_point = (unsigned short)y;
            track_write_point = track_write_point + 1;
            track_path_points++;
        }
        if ((CELL_OK(*(unsigned char *)(pixel - 1 + saved_screen)) ? 1 : 0)) {
            follow_track_line(x - 1, y);
        }
        if ((CELL_OK(*(unsigned char *)(pixel + 1 + saved_screen)) ? 1 : 0)) {
            follow_track_line(x + 1, y);
        }
        if ((CELL_OK(*(unsigned char *)(pixel - 0x280 + saved_screen)) ? 1 : 0)) {
            follow_track_line(x, y - 1);
        }
        if ((CELL_OK(*(unsigned char *)(pixel + 0x280 + saved_screen)) ? 1 : 0)) {
            follow_track_line(x, y + 1);
        }
        if ((CELL_OK(*(unsigned char *)(pixel - 0x281 + saved_screen)) ? 1 : 0)) {
            follow_track_line(x - 1, y - 1);
        }
        if ((CELL_OK(*(unsigned char *)(pixel + 0x281 + saved_screen)) ? 1 : 0)) {
            follow_track_line(x + 1, y + 1);
        }
        if ((CELL_OK(*(unsigned char *)(pixel - 0x27f + saved_screen)) ? 1 : 0)) {
            follow_track_line(x + 1, y - 1);
        }
        if ((CELL_OK(*(unsigned char *)(pixel + 0x27f + saved_screen)) ? 1 : 0)) {
            follow_track_line(x - 1, y + 1);
        }
    }
}
