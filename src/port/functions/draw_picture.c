/* Replaces src/game/functions/draw_picture.c.
 *
 * Changed: tells the HD compositor which pixels were drawn, so that a box or panel recorded before
 * does not dim them.
 */
#include "../hud_bridge.h"

extern int picture_target;
extern int picture_target_start;
extern int framebuffer;

void draw_picture(int picture, int x, int y, int width, int height, unsigned char *pictures)
{
    int unread_8;
    int the_pictures;
    int i;
    int j;

    the_pictures = (int)pictures;
    if (picture < 0) {
    }
    else {
        picture_target = framebuffer;
        picture_target_start = framebuffer;
        if (x < 0) {
        }
        else {
            if (width + x > 0x27f) {
            }
            else {
                if (y < 0) {
                }
                else {
                    if (height + y > 0x1cb) {
                    }
                    else {
                        pictures += height * width * picture;
                        hud_drawn_on_page(hud_current_window_handle(), x, y, width, height, pictures, width, 1);
                        picture_target += y * 0x280 + x;
                        unread_8 = picture_target;
                        for (j = 0; height > j; j++) {
                            for (i = 0; width > i; i++) {
                                if (*pictures != 0) {
                                    *(char *)(picture_target) = *pictures;
                                }
                                pictures++;
                                picture_target++;
                            }
                            picture_target -= width;
                            picture_target += 0x280;
                        }
                    }
                }
            }
        }
    }
}
