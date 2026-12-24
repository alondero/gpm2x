/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eded0.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#define WinGStretchBlt WinGStretchBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#undef WinGStretchBlt

extern unsigned int movie_dc;
extern int movie_script;
extern int movie_caption_lines[];
extern int movie_script_frame;
extern int movie_screen_x;
extern char movie_flags;
extern int movie_screen_y;
extern int movie_width;
extern int movie_frame;
extern int movie_height;
extern unsigned int window_dc;
unsigned int draw_movie_frame(int buffer, int *chunk);
int read_movie_script_line(void);
int allocate_movie_frame(int *frame, int size);
int free_movie_frame(int *frame);
unsigned int read_movie(LPVOID buffer, int size);
int read_movie_frame(int *frame, unsigned int size);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

int next_movie_frame(void)
{
    int buffer[4];
    int i;
    int frame_2[2];
    int this_size;

    i = read_movie(buffer, 0x10);
    if (i >= 0) {
        if ((buffer[1] & 0xffff) == 0xf1fa) {
            this_size = buffer[0] - 0x10;
            if ((0 < this_size) && ((i = allocate_movie_frame(frame_2, this_size)) >= 0)) {
                i = read_movie_frame(frame_2, this_size);
                if (i >= 0) {
                    i = draw_movie_frame(buffer, frame_2[0]);
                    if (movie_script != 0 && (movie_frame == movie_script_frame)) {
                        for (i = 0; movie_caption_lines[0] > i; i = i + 1) {
                        }
                    }
                }
                free_movie_frame(frame_2);
            }
            if (((movie_flags & 0x10) == 0x10) == 0) {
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
            if (movie_frame++ == movie_script_frame) {
                read_movie_script_line();
            }
        }
        else {
            i = -3;
        }
    }
    return i;
}
