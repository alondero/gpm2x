/* Replaces src/game/functions/draw_panel_box.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders modal dialog panels as frosted
 * translucent HD glass boxes with metallic headers and drop shadows via hud.c.
 */
#include "../hud_bridge.h"

extern unsigned char text_colour;
extern unsigned char panel_pictures;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int glyph_index;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void draw_panel_box(int x, int y, int tiles_across, int tiles_down, unsigned int text)
{
    int j;
    int i;

    if (option(OPTION_VECTOR_UI) && option(OPTION_MODERN_FONTS)) {
        hud_add_panel_box(hud_current_window_handle(), x, y, tiles_across * 0x20, tiles_down * 0x20,
            (const char *)text);
        text_colour = 10;
        return;
    }

    tiles_across = tiles_across - 2;
    tiles_down = tiles_down - 2;
    glyph_index = 0;
    glyph_x = x;
    glyph_y = y;
    draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    glyph_index = glyph_index + 1;
    for (i = 0; i < tiles_across; i = i + 1) {
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    glyph_index = glyph_index + 1;
    glyph_x = glyph_x + 0x20;
    draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    for (j = 0; j < tiles_down; j = j + 1) {
        glyph_index = 3;
        glyph_x = x;
        glyph_y = glyph_y + 0x20;
        draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
        glyph_index = 4;
        for (i = 0; i < tiles_across; i = i + 1) {
            glyph_x = glyph_x + 0x20;
            draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
        }
        glyph_index = 5;
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    glyph_index = 6;
    glyph_x = x;
    glyph_y = glyph_y + 0x20;
    draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    glyph_index = 7;
    for (i = 0; i < tiles_across; i = i + 1) {
        glyph_x = glyph_x + 0x20;
        draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    }
    glyph_index = 8;
    glyph_x = glyph_x + 0x20;
    draw_shadowed_picture(glyph_index, glyph_x, glyph_y, 0x20, 0x20, &panel_pictures);
    text_colour = 0xb;
    draw_centred_text(text, x + ((tiles_across + 2) * 0x20) / 2, y + 8, 0);
    text_colour = 10;
}
