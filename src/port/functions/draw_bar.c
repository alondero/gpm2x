/* Replaces src/game/functions/draw_bar.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders smooth HD gradient progress and
 * telemetry bars with crisp bevel frames and modern numeric labels via hud.c.
 */
#include "../hud_bridge.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int shade_area(int x, int y, int width, int height, int shade);
int sprintf();

void draw_bar(int x, int y, int width, int height, int value, int maximum, int flags)
{
    int shade_step;
    int i;
    int filled_length;
    char text_9[20];
    int old_colour_9;

    old_colour_9 = (int)text_colour;
    if (value < 0) {
        value = 0;
    }
    if (maximum < value) {
        value = maximum;
    }
    if (option(OPTION_VECTOR_UI)) {
        int fill_milli = maximum <= 0 ? (width > 0 ? 1000 / width : 0) : (value * 1000) / maximum;
        int lx = (flags & 1) != 0 ? (width + x + 6) : (width + x + 0x3c);
        text_9[0] = 0;
        if ((flags & 4) == 0) {
            if ((flags & 2) != 0) {
                sprintf(text_9, "%d", value);
            }
            else {
                sprintf(text_9, "%d %%", value);
            }
        }
        hud_add_stat_bar(hud_current_window_handle(), x, y, width, height, fill_milli,
            (flags & 0x10) != 0, 0, 0x17, 0x21, (flags & 8) == 0, text_9, lx, y);
        text_colour = (unsigned char)old_colour_9;
        return;
    }

    if (maximum == 0) {
        filled_length = 1;
    }
    else {
        filled_length = (value * width) / maximum;
    }
    if ((flags & 8) == 0) {
        shade_area(x, y, width + 1, height + 1, 0x700);
    }
    if ((flags & 0x10) != 0) {
        filled_length = width - filled_length;
        for (i = width; filled_length <= i; i = i - 1) {
            shade_step = 10 - ((i * 100) / width) / 10;
            draw_line(x + i, y, x + i, height + y + 1,
                shade_step + 0x17);
        }
    }
    else {
        for (i = 0; i < filled_length; i = i + 1) {
            shade_step = ((i * 100) / width) / 10;
            draw_line(x + i, y, x + i, height + y + 1,
                shade_step + 0x17);
        }
    }
    if ((flags & 8) == 0) {
        draw_bevel(x - 1, y - 1, width + x + 1, height + y + 1, 0xca, 10, 0);
    }
    text_colour = 0xb;
    if ((flags & 4) == 0) {
        if ((flags & 2) != 0) {
            sprintf(text_9, "%d", value);
        }
        else {
            sprintf(text_9, "%d %%", value);
        }
        if ((flags & 1) != 0) {
            draw_text(text_9, width + x + 6, y, 0);
        }
        else {
            draw_text(text_9, width + x + 0x3c, y, 0);
        }
    }
    text_colour = (unsigned char)old_colour_9;
}
