/* Replaces src/game/functions/draw_picture.c.
 *
 * Changed: with OPTION_MODERN_ICONS, a picture that gpm2x has an icon for becomes that icon (the bar below the menu, the
 * weather, ticks and crosses). Every other picture is drawn as before; the HD compositor is told which pixels, so that a
 * box, a panel or an icon recorded before does not lie over them, and src/port/livery.c is told what was drawn, so that
 * the picture of a car is shown in the colours the player chose.
 */
#include "../button_icons.h"
#include "../hud_bridge.h"
#include "../livery.h"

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
    if (picture >= 0 && draw_button_icon(the_pictures + height * width * picture, x, y, width, height, 0, 0)) {
        return;
    }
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
                        livery_drawn(pictures - height * width, x, y, width, height);
                    }
                }
            }
        }
    }
}
