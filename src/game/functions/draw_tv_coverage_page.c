/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00525f40.

#include "control.h"
#include "car.h"
#include "team.h"
#include "text.h"

extern int app_instance;
extern int graphics_buffer;
extern char text_buffer[];
extern char text_colour;
extern int draw_text();
extern int driver_name();
extern int draw_picture();
extern int draw_half_size_picture();
extern int draw_page_background();
extern int draw_aligned_text();
extern int draw_view_car();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_tv_coverage_page(void)
{
    int car_8;
    int other_name;
    int d;
    int count_k;
    int picture_4;
    int count_l;
    int the_team;
    int the_other_team;
    int lines;
    int driver_2;
    int c;

    draw_page_background(0x65);
    draw_aligned_text(load_text(0x233f), 0xb, 0x16, 0xa, 0, 0);
    draw_aligned_text(load_text(0x233f), 9, 0x14, 0xdc, 0, 0);
    the_team = 0xd;
    count_k = 0;
    for (the_other_team = 0; the_other_team < the_team; the_other_team++) {
        if (teams[the_other_team].control != 2) {
            if (teams[the_other_team].race_driver[0] >= 0) {
                count_k++;
            }
            if (teams[the_other_team].race_driver[1] >= 0) {
                count_k++;
            }
        }
    }
    count_k = the_team & -2;
    lines = the_team * 2;
    count_l = 0;
    text_colour = 0xb;
    for (the_other_team = 0; lines > the_other_team; the_other_team++) {
        if (teams[the_other_team >> 1].control != 2) {
            car_8 = teams[the_other_team >> 1].race_driver[the_other_team & 1];
            if (car_8 >= 0) {
                driver_2 = cars[car_8].driver;
                the_team = cars[car_8].team;
                other_name = driver_name(driver_2);
                if (count_l >= count_k) {
                    c = 0x14a;
                }
                else {
                    c = 0x14;
                }
                draw_half_size_picture(teams[the_other_team >> 1].logo, c, (count_l >= count_k ? (count_l - count_k) * 0x14 : count_l * 0x14) + 0x57, 0x20, 0x20, graphics_buffer);
                draw_text(other_name, c + 0x14, (count_l >= count_k ? (count_l - count_k) * 0x14 : count_l * 0x14) + 0x57, 0);
                count_l++;
            }
        }
    }
    draw_text(load_text(0x2749), 0x14, 0x159, 0);
    for (picture_4 = 0; picture_4 < 3; picture_4++) {
        c = picture_4 * 0x14 + 0x96;
        draw_picture(picture_4, c, 0x3e, 0x14, 0x14, graphics_buffer + 0xa000);
        c = picture_4 * 0x14 + 0x1cc;
        draw_picture(picture_4, c, 0x3e, 0x14, 0x14, graphics_buffer + 0xa000);
        if (picture_4 < 3) {
            d = picture_4 * 0x15 + 0x16b;
            c = 0x14;
            draw_picture(picture_4, c, d, 0x14, 0x14, graphics_buffer + 0xa000);
        }
        draw_text(load_text(picture_4 + 0x206c), c + 0x19, d + 2, 0);
    }
    draw_text(load_text(0x2521), page_controls[3].left + 0x1c, page_controls[3].top - 0x14, 0);
    draw_text(load_text(0x2685), page_controls[3].left + 0x1c, page_controls[3].top + 4, 0);
    draw_text(load_text(0x2686), page_controls[4].left + 0x1c, page_controls[4].top + 4, 0);
    draw_view_car(0);
}
