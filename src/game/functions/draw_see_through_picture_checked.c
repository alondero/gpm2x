/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004092f0.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int picture_target;
extern int picture_target_start;
extern int framebuffer;

void draw_see_through_picture_checked(int picture, int x, int y, int width, int height, unsigned char *pictures)
{
    char unread_8;
    int k;
    int unread_2;
    int the_unread;
    int n;

    the_unread = (int)pictures;
    if (picture < 0) {
    }
    else {
        picture_target = framebuffer;
        unread_8 = *(char *)(picture_target);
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
                    if (y + height > 0x1cb) {
                    }
                    else {
                        pictures += (int)((unsigned int)width * picture) * height;
                        picture_target += y * 0x280 + x;
                        unread_2 = picture_target;
                        for (n = 0; n < height; n++) {
                            for (k = 0; width > k; k++) {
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
