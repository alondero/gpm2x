/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00446c30.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern unsigned char link_service_names;
extern unsigned char text_colour;
extern unsigned char panel_pictures;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int glyph_index;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_link_service_button(int x, int y, int tiles, int pressed, unsigned int unused_text, int service,
    int redraw)
{
    int i;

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
    draw_centred_text(&link_service_names + service * 0x32, (unsigned int)(pressed != 0) - tiles * 0x10 + glyph_x,
        (unsigned int)(pressed != 0) + glyph_y + 6, 0);
    if (redraw != 0) {
        show_area(x, y, tiles * 0x20 + 0x40, 0x20);
    }
}
