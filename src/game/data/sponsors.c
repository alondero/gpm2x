/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Sponsor zones on the car and the goods for sale.
 *
 * Starting values of the original program; see README.md in this folder for what the licence covers.
 */

/* Interest that counts as full, by sponsors[].wealth. */
int interest_wanted[5] = {750, 500, 350, 175, 0};

/* An older copy of the two tables below, which no code uses. */
int unused_zone_x[22] = {
    264, 263, 266, 69, 112, 132, 269, 476, 478, 472, 536, 540, 549, 455, 462, 486, 536, 574, 583, 249, 50, 111
};

int unused_zone_y[22] = {
    171, 237, 34, 49, 102, 208, 102, 211, 251, 302, 215, 260, 323, 80, 112, 69, 69, 84, 112, 78, 351, 351
};

/* The 22 zones on the picture of the car. */
int sponsor_zone_x[22] = {
    265, 263, 266, 69, 112, 135, 269, 476, 478, 472, 536, 540, 549, 455, 462, 486, 536, 574, 583, 249, 50, 111
};

int sponsor_zone_y[22] = {
    175, 237, 34, 49, 102, 208, 102, 211, 251, 302, 215, 260, 323, 80, 112, 69, 69, 84, 112, 78, 351, 351
};

int sponsor_zone_width[22] = {
    105, 104, 81, 87, 20, 37, 37, 37, 37, 37, 37, 37, 37, 30, 36, 33, 33, 30, 38, 50, 61, 61
};

int sponsor_zone_height[22] = {
    50, 36, 18, 20, 120, 27, 27, 27, 27, 27, 27, 27, 27, 24, 21, 21, 21, 24, 25, 22, 54, 54
};

/* Price class of each zone, 0 to 4. */
int zone_class[22] = {0, 0, 1, 1, 0, 1, 1, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 2, 1, 1};

unsigned char sponsor_zone_blink = 0;

/* The 20 kinds of goods: place on the page, value in thousands for each race, length of a licence in races. */
int goods_x[20] = {
    280, 352, 424, 496, 568, 280, 352, 424, 496, 568, 280, 352, 424, 496, 568, 280, 352, 424, 496, 568
};

int goods_y[20] = {
    120, 120, 120, 120, 120, 192, 192, 192, 192, 192, 296, 296, 296, 296, 296, 368, 368, 368, 368, 368
};

int goods_values[20] = {8, 10, 5, 1, 5, 5, 2, 2, 10, 5, 3, 2, 1, 1, 1, 5, 8, 10, 4, 4};

unsigned char goods_licence_races[20] = {4, 2, 10, 10, 10, 8, 5, 5, 4, 4, 6, 4, 2, 16, 5, 5, 4, 8, 10, 10};

/* One value more than there are goods. */
unsigned char goods_waiting_races[21] = {0, 2, 10, 14, 17, 14, 12, 10, 14, 16, 20, 17, 17, 16, 14, 10, 1, 12, 10, 6, 7};

/* Interest that a licence adds, by sponsor and goods. Every row is the same. */
unsigned char goods_interest[20][20] = {
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3},
    {0, 1, 5, 7, 10, 7, 6, 5, 7, 8, 10, 9, 8, 7, 5, 0, 6, 5, 3, 3}
};

unsigned char goods_flags[20] = {5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10};

unsigned short walking_figure_x = 298;
char walking_figure_state = 0;
unsigned char walking_figure_picture = 0;
