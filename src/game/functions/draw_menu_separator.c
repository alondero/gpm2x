/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00405150.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern unsigned char menu_box_tiles;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int glyph_index;
int draw_tile(char *pictures);

void draw_menu_separator(int x, unsigned int y, int tiles)
{
    int i;

    tiles = tiles - 2;
    glyph_index = 9;
    glyph_x = x;
    glyph_y = glyph_y + 0x10;
    draw_tile(&menu_box_tiles);
    glyph_index = 10;
    for (i = 0; tiles > i; i = i + 1) {
        glyph_x = glyph_x + 0x10;
        draw_tile(&menu_box_tiles);
    }
    glyph_index = 0xb;
    glyph_x = glyph_x + 0x10;
    draw_tile(&menu_box_tiles);
}
