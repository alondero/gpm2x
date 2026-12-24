/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045aa80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"
#include "rules.h"

extern int part_shelf_y[];
extern char tick_cross_pictures;
extern int graphics_buffer;
extern int page_choice_3;
extern short player_team;
extern int marked_part;
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_see_through_picture(int picture, int x, int y, int width, int height, int pictures, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();

void draw_shelf_part(unsigned int place)
{
    int the_cache;
    unsigned char x_offsets[216];
    int k;
    unsigned int frame_colour;
    unsigned char the_offset_y[16];
    unsigned int part_owned_2;
    int j;
    unsigned int shade_2;

    x_offsets[0] = 3;
    x_offsets[1] = 3;
    x_offsets[2] = 3;
    x_offsets[3] = 3;
    x_offsets[4] = 4;
    x_offsets[5] = 4;
    x_offsets[6] = 4;
    x_offsets[7] = 4;
    x_offsets[8] = 4;
    x_offsets[9] = 4;
    x_offsets[10] = 4;
    x_offsets[0xb] = 4;
    x_offsets[0xc] = 4;
    x_offsets[0xd] = 4;
    x_offsets[0xe] = 4;
    x_offsets[0xf] = 4;
    the_offset_y[0] = 4;
    the_offset_y[1] = 4;
    the_offset_y[2] = 4;
    the_offset_y[3] = 4;
    the_offset_y[4] = 5;
    the_offset_y[5] = 5;
    the_offset_y[6] = 5;
    the_offset_y[7] = 5;
    the_offset_y[8] = 6;
    the_offset_y[9] = 6;
    the_offset_y[10] = 6;
    the_offset_y[0xb] = 6;
    the_offset_y[0xc] = 6;
    the_offset_y[0xd] = 6;
    the_offset_y[0xe] = 6;
    the_offset_y[0xf] = 6;
    the_cache = marked_part;
    sprintf((char *)(x_offsets + 0x10), "part\\part%d.edy", page_choice_3);
    part_owned_2 = (unsigned int)teams[0].part_owned[page_choice_3][(player_team * 0xe78 + place)];
    if ((int)place >= 0x10) {
    }
    else {
        load_file_block(x_offsets + 0x10, graphics_buffer, 0x14a0, part_owned_2);
        if (marked_part == place) {
            frame_colour = 0xb;
            shade_2 = 0;
        }
        else {
            frame_colour = 10;
            shade_2 = 0x700;
        }
        k = (*(&part_shelf_y[0] + ((int)place >> 2))) + (unsigned int)the_offset_y[place];
        j = (unsigned int)x_offsets[place] + (place & 3) * 0x45 + 0xb6;
        draw_see_through_picture(0, j, k, 0x3c, 0x2c, graphics_buffer, shade_2);
        draw_bevel(j, k, j + 0x3c, k + 0x2c, frame_colour, frame_colour, 0);
        if ((int)rules.newest_legal_part[page_choice_3] < (int)place) {
            draw_picture(2, j + 0xf, k + 9, 0x28, 0x24, &tick_cross_pictures);
        }
        show_area(j, k, 0x3d, 0x2d);
    }
}
