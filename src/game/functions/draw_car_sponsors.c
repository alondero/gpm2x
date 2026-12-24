/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00479d40.

int draw_car_sponsor(int team, int place, int position, unsigned int sponsor, int redraw);

void draw_car_sponsors(unsigned int team, unsigned int seat, int all_zones)
{
    unsigned int all_places[17];
    unsigned int i;
    unsigned int large_places[5];

    i = 0;
    large_places[0] = 3;
    large_places[1] = 4;
    large_places[2] = 5;
    large_places[3] = 0x14;
    large_places[4] = 0x15;
    all_places[0] = 0;
    all_places[1] = 1;
    all_places[2] = 2;
    all_places[3] = 6;
    all_places[4] = 7;
    all_places[5] = 8;
    all_places[6] = 9;
    all_places[7] = 10;
    all_places[8] = 0xb;
    all_places[9] = 0xc;
    all_places[10] = 0xd;
    all_places[11] = 0xe;
    all_places[12] = 0xf;
    all_places[13] = 0x10;
    all_places[14] = 0x11;
    all_places[15] = 0x12;
    all_places[16] = 0x13;
    for (; i < 5; i = i + 1) {
        draw_car_sponsor(team, seat, large_places[i], 0xffffffff, 0);
    }
    if (all_zones != 0) {
        for (i = 0; i < 0x11; i = i + 1) {
            draw_car_sponsor(team, seat, all_places[i], 0xffffffff, 0);
        }
    }
}
