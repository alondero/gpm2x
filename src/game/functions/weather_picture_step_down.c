/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004faa90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma intrinsic(memset)

extern int weather_picture_step;
extern unsigned int scratch_buffer;
int stop_page_timer();
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(int x, int y, int width, int height);
int show_page(int flags);
int restore_area(int x, int y, int width, int height);

void weather_picture_step_down(void)
{
    int j;
    int i;
    int pictures;
    int picture_rows [64];

    picture_rows[0] = 0;
    picture_rows[1] = 1;
    picture_rows[2] = 2;
    picture_rows[3] = 3;
    picture_rows[4] = 4;
    picture_rows[5] = 5;
    picture_rows[6] = 6;
    picture_rows[7] = 7;
    picture_rows[8] = 0xffffffff;
    picture_rows[9] = 0;
    picture_rows[10] = 1;
    picture_rows[0xb] = 3;
    picture_rows[0xc] = 4;
    picture_rows[0xd] = 6;
    picture_rows[0xe] = 7;
    picture_rows[0xf] = 0xffffffff;
    picture_rows[0x10] = 0xffffffff;
    picture_rows[0x11] = 0xffffffff;
    picture_rows[0x12] = 0;
    picture_rows[0x13] = 2;
    picture_rows[0x14] = 4;
    picture_rows[0x15] = 6;
    picture_rows[0x16] = 0xffffffff;
    picture_rows[0x17] = 0xffffffff;
    picture_rows[0x18] = 0xffffffff;
    picture_rows[0x19] = 0xffffffff;
    picture_rows[0x1a] = 0xffffffff;
    picture_rows[0x1b] = 0;
    picture_rows[0x1c] = 6;
    picture_rows[0x1d] = 0xffffffff;
    picture_rows[0x1e] = 0xffffffff;
    picture_rows[0x1f] = 0xffffffff;
    picture_rows[0x20] = 0xffffffff;
    picture_rows[0x21] = 0xffffffff;
    picture_rows[0x22] = 0xffffffff;
    picture_rows[0x23] = 0;
    picture_rows[0x24] = 0xffffffff;
    picture_rows[0x25] = 0xffffffff;
    picture_rows[0x26] = 0xffffffff;
    picture_rows[0x27] = 0xffffffff;
    memset(picture_rows + 0x28, 0, 0x18 * 4);
    restore_area(0x113, 0x4c, 0x40, 0x40);
    if (weather_picture_step < 5) {
        for (i = 0; i < 8; i = i + 1) {
            for (j = 0; j < 8; j = j + 1) {
                pictures = scratch_buffer + 0x1000;
                pictures = pictures +
                    *(int *)((int)picture_rows + (weather_picture_step * 8) * 4 + j * 4) * 0x40 + i * 0x200;
                if (((int (*)[8])picture_rows)[weather_picture_step][j] >= 0) {
                    draw_picture(0, 0x113, i * 8 + j + 0x4c, 0x40, 1, (char *)pictures);
                }
            }
        }
    }
    else if (weather_picture_step < 10) {
        for (i = 0; i < 8; i = i + 1) {
            for (j = 0; j < 8; j = j + 1) {
                pictures = scratch_buffer;
                pictures = pictures +
                    ((int (*)[8])picture_rows)[9 - weather_picture_step][j] * 0x40 + i * 0x200;
                if (((int (*)[8])picture_rows)[9 - weather_picture_step][j] >= 0) {
                    draw_picture(0, 0x113, i * 8 + j + 0x4c, 0x40, 1, (char *)pictures);
                }
            }
        }
    }
    else {
        stop_page_timer();
        show_page(0);
    }
    weather_picture_step = weather_picture_step + 1;
    show_area(0x113, 0x4c, 0x40, 0x40);
}
