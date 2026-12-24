/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047a060.

#include "team.h"

extern unsigned char sponsor_zone_picture;
extern int sponsor_zone_x[];
extern unsigned int sponsor_zone_y[];
extern unsigned int sponsor_zone_width[];
extern unsigned int sponsor_zone_height[];
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int load_zone_picture(int position, unsigned int block, unsigned int buffer);

void draw_car_sponsor(unsigned int team, int seat, int position, unsigned int sponsor, int redraw)
{
    int x;
    int the_sponsor;

    if (sponsor == 0xffffffff) {
        the_sponsor = (unsigned int)teams[team].sponsor[position];
    }
    else {
        the_sponsor = sponsor;
    }
    if (the_sponsor == 0xff) {
    }
    else {
        x = sponsor_zone_x[position];
        switch (seat) {
        case 0:
            break;
        case 1:
            x = x + 0xd7;
            break;
        case 2:
            x = x + 0x1ae;
            break;
        }
        load_zone_picture(position, the_sponsor, &sponsor_zone_picture);
        draw_picture(0, x, sponsor_zone_y[position],
            sponsor_zone_width[position],
            sponsor_zone_height[position], &sponsor_zone_picture);
        if (redraw != 0) {
            show_area(x, sponsor_zone_y[position],
                sponsor_zone_width[position],
                sponsor_zone_height[position]);
        }
    }
}
