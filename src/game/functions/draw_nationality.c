/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043fe60.

extern int unused_0;
extern int chosen_nationality;
extern int panel_y;
extern char text_colour;
extern int panel_x;
extern int graphics_buffer;
extern int country_names[];
extern int draw_centred_text();
extern int draw_bevel();
extern int draw_picture();
extern int shade_area();
extern int show_area();

void draw_nationality(int picture, int redraw)
{
    int x;
    int y;

    x = picture % 4 * 0x66 + 0xf;
    y = picture / 4 * 0x39 + 0x23;
    x += panel_x;
    y += panel_y;
    if (redraw != 0) {
        shade_area(x - 3, y - 3, 0x46, 0x34, 0x400);
    }
    draw_picture(picture, x, y, 0x40, 0x20, graphics_buffer);
    if (chosen_nationality == picture) {
        text_colour = 0xdc;
        draw_bevel(x - 1, y - 1, x + 0x40, y + 0x20, 0xb, 0xb, 0);
        draw_bevel(x - 2, y - 2, x + 0x41, y + 0x21, 0xb, 0xb, 0);
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(country_names[picture], x + 0x20, y + 0x23, 0);
    if (redraw != 0) {
        show_area(x - 3, y - 3, 0x46, 0x34);
    }
}
