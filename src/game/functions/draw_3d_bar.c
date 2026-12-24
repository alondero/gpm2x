/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047c3e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int memory_dc;
extern unsigned int palette;

void draw_3d_bar(int x, int y, int width, int height, int depth_x, int depth_y,
    int front_colour, int side_colour, int top_colour)
{
    HBRUSH the_brush_second;
    HBRUSH brush_first;
    PALETTEENTRY this_colours[256];
    HGDIOBJ old_object_3;
    int i;
    int coord_2[8];
    int right;

    right = width + x;
    i = y;
    GetPaletteEntries(palette, 0, 0x100, this_colours);
    brush_first = CreateSolidBrush(RGB(this_colours[front_colour].peRed, this_colours[front_colour].peGreen, this_colours[front_colour].peBlue));
    old_object_3 = SelectObject(memory_dc, brush_first);
    SelectObject(memory_dc, GetStockObject(7));
    y = y + height;
    height = -height;
    coord_2[0] = x;
    coord_2[1] = y;
    coord_2[2] = depth_x + x;
    coord_2[3] = y - depth_y;
    coord_2[4] = depth_x + width + x;
    coord_2[5] = y - depth_y;
    coord_2[6] = width + x;
    coord_2[7] = y;
    Polygon(memory_dc, (POINT *)coord_2, 4);
    the_brush_second = CreateSolidBrush(RGB(this_colours[top_colour].peRed, this_colours[top_colour].peGreen, this_colours[top_colour].peBlue));
    DeleteObject(SelectObject(memory_dc, the_brush_second));
    coord_2[0] = width + x;
    coord_2[1] = i;
    coord_2[2] = depth_x + width + x;
    coord_2[3] = i - depth_y;
    Polygon(memory_dc, (POINT *)coord_2, 4);
    if (height == 0) {
    }
    else {
        brush_first = CreateSolidBrush(RGB(this_colours[side_colour].peRed, this_colours[side_colour].peGreen, this_colours[side_colour].peBlue));
        DeleteObject(SelectObject(memory_dc, brush_first));
        coord_2[2] = x;
        coord_2[3] = i;
        coord_2[4] = x;
        coord_2[5] = y;
        Polygon(memory_dc, (POINT *)coord_2, 4);
        DeleteObject(SelectObject(memory_dc, old_object_3));
    }
}
