/* Replaces src/game/functions/draw_half_size_picture.c.
 *
 * Changed: tells the HD compositor which pixels were drawn, so that a box or panel recorded before
 * does not dim them.
 */
#include "../hud_bridge.h"

extern int framebuffer;

void draw_half_size_picture(int logo, int x, int y, int width, int height, unsigned char *pictures)
{
    int screen;
    char *this_screen;
    int i;
    int j;

    this_screen = (char *)framebuffer;
    if (x < 0) {
    }
    else {
        if ((width >> 1) + x > 0x27f) {
        }
        else {
            if (y < 0) {
            }
            else {
                if ((height >> 1) + y > 0x1cb) {
                }
                else {
                    pictures += height * width * logo;
                    hud_drawn_on_page(hud_current_window_handle(), x, y, width >> 1, height >> 1, pictures, width * 2, 2);
                    this_screen += y * 0x280 + x;
                    screen = (int)this_screen;
                    for (j = 0; height > j; j++) {
                        if ((j & 1) != 0) {
                            pictures += width;
                        }
                        else {
                            for (i = 0; width > i; i++) {
                                if (*pictures != 0) {
                                    *this_screen = *pictures;
                                }
                                pictures++;
                                if ((i & 1) != 0) {
                                    this_screen++;
                                }
                            }
                            this_screen -= width >> 1;
                            this_screen += 640;
                        }
                    }
                }
            }
        }
    }
}
