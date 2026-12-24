/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00450820.

#include "settings.h"

extern unsigned int icon_bar_pictures;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);

void draw_icon_bar(void)
{
    int count;

    count = 0;
    while ((count < 10 && ((unsigned char)settings.icon_bar_icons[count] != 0xfa))) {
        draw_picture((unsigned int)(unsigned char)settings.icon_bar_icons[count] * 2 + 1, count * 0x14, 0x15, 0x14, 0x14,
            icon_bar_pictures);
        count = count + 1;
    }
}
