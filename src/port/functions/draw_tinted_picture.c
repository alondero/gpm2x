/* Replaces src/game/functions/draw_tinted_picture.c.
 *
 * Changed: with OPTION_MODERN_ICONS, a picture that gpm2x has an icon for becomes that icon, on a lit button.
 */
#include "../button_icons.h"

extern char mixed_picture[];
extern char shading[];
extern int draw_picture();
// Unused: the compiler orders the factors of a long product by where it has stored them, which these shift.
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;

void draw_tinted_picture(int picture, int x, int y, int width, int height, int picture_data, int shade)
{
    int *row_table;
    int row_offsets[13];
    int a;
    int p;
    char *mixed_picture_n;
    unsigned char *picture_data_p;

    if (picture >= 0 && draw_button_icon(picture_data + height * width * picture, x, y, width, height, 1, 1)) {
        return;
    }
    picture_data_p = (unsigned char *)picture_data;
    mixed_picture_n = mixed_picture;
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
    row_table = (int *)&row_offsets[0];
    picture_data_p += picture * width * height;
    for (a = 0; a < height; a++) {
        for (p = 0; p < width; p++) {
            if (*picture_data_p <= 6 && *picture_data_p != 0) {
                *mixed_picture_n = shading[row_table[*picture_data_p] + shade];
            }
            else {
                *mixed_picture_n = *picture_data_p;
            }
            picture_data_p++;
            mixed_picture_n++;
        }
    }
    draw_picture(0, x, y, width, height, (int)mixed_picture);
}
