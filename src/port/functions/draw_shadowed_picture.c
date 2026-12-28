/* Replaces src/game/functions/draw_shadowed_picture.c.
 *
 * Changed: with OPTION_MODERN_ICONS, a picture that gpm2x has an icon for becomes that icon, on a button that lets the page
 * show through as before.
 */
#include "../button_icons.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int saved_screen;
extern unsigned char mixed_picture;
extern unsigned char shading[];
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int palette_is_black(void);

void draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures)
{
    unsigned int *row_table;
    unsigned int row_offsets[13];
    int a;
    int p;
    unsigned char *target_7;
    unsigned char *saved_n;
    unsigned char *this_pictures;

    if (picture >= 0 && draw_button_icon(pictures + height * width * picture, x, y, width, height, width > 0x10, 0)) {
        return; /* the pictures in a menu, 16 wide, stay on their line of it */
    }
    saved_n = (unsigned char *)saved_screen;
    this_pictures = (unsigned char *)pictures;
    target_7 = &mixed_picture;
    row_offsets[0] = 0;
    row_offsets[1] = 0;
    row_offsets[2] = 0x100;
    row_offsets[3] = 0x400;
    row_offsets[4] = 0x500;
    row_offsets[5] = 0x600;
    row_offsets[6] = 0x700;
    row_offsets[7] = 0x800;
    row_offsets[8] = 0x900;
    row_offsets[9] = 0xc00;
    row_offsets[10] = 0xd00;
    row_offsets[11] = 0xe00;
    row_offsets[12] = 0xf00;
    row_table = &row_offsets[0];
    saved_n += y * 0x280 + x;
    this_pictures += height * width * picture;
    if (palette_is_black() != 0) {
        row_table = &row_offsets[6];
    }
    for (a = 0; a < height; a = a + 1) {
        for (p = 0; p < width; p = p + 1) {
            if ((*this_pictures <= 6) && (*this_pictures != 0)) {
                *target_7 = shading[(unsigned int)*saved_n + row_table[*this_pictures]];
            }
            else {
                *target_7 = *this_pictures;
            }
            saved_n = saved_n + 1;
            this_pictures = this_pictures + 1;
            target_7 = target_7 + 1;
        }
        saved_n = saved_n + 0x280;
        saved_n = saved_n - width;
    }
    draw_picture(0, x, y, width, height, &mixed_picture);
}
