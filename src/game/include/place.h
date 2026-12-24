/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Two small structures that functions of the race return by value.
 *
 * Four bytes come back in one register, so the exact code of a caller shows a plain integer that it then takes
 * apart. point_beside_car (0x004a1b80) and pit_stop_time (0x0052fd50) build them.
 */
#ifndef PLACE_H
#define PLACE_H

struct map_point {
    short x;                            /* +0x00 pixels on the track picture, as cars[].x */
    short y;                            /* +0x02 */
};

struct pit_stop {
    short time;                         /* +0x00 thousandths of a second */
    short problem;                      /* +0x02 0 none, 1 tyres, 2 fuel, 3 anything else; its text is
                                         * load_text(problem + 0x92f), and the original shows one about tyres for 2 */
};

#endif
