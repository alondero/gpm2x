/* Replaces src/game/functions/draw_wide_button.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders wide choice buttons (Difficulty,
 * Scenarios, etc.) as native-resolution translucent glass buttons via hud.c.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "../hud_bridge.h"

extern int unused_0;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned char panel_pictures;
extern int glyph_x;
extern int glyph_y;
extern int app_instance;
extern int glyph_index;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_wide_button(int x, int y, int tiles, int pressed, int first_text, int text_number, int redraw)
{
    int i;

    if (option(OPTION_VECTOR_UI)) {
        const char *lbl = (const char *)load_text(text_number + first_text);
        int bw = (tiles + 2) * 0x20;
        hud_add_glass_button(hud_current_window_handle(), x, y, bw, 0x1a, pressed != 0, 0, 0,
            lbl, x + bw / 2, y + 6, 0, 0, 0, 1);
        if (redraw != 0) {
            show_area(x, y, 0xc0, 0x20);
        }
        return;
    }

    glyph_x = x;
    glyph_y = y;
    if (pressed != 0) {
        glyph_index = 0xc;
    }
    else {
        glyph_index = 9;
    }
    draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    glyph_index = glyph_index + 1;
    for (i = 0; i < tiles; i = i + 1) {
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    glyph_index = glyph_index + 1;
    glyph_x = glyph_x + 0x20;
    draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    text_colour = 0xb;
    draw_centred_text(load_text(text_number + first_text), (unsigned int)(pressed != 0) - tiles * 0x10 + glyph_x,
        (unsigned int)(pressed != 0) + glyph_y + 6, 0);
    if (redraw != 0) {
        show_area(x, y, 0xc0, 0x20);
    }
}
