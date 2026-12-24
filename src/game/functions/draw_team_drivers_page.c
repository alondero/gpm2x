/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004134c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "control.h"
#include "driver.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int page_subject;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned short current_year;
extern unsigned char * short_rating_bars[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_grouped_number(long number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int load_helmet(unsigned int driver);
int draw_signed_driver(unsigned int team, int seat, int redraw);
int draw_negotiation_strip(void);
unsigned int draw_driver_salary(int driver, unsigned int x, unsigned int y, int with_currency);
int find_driver(unsigned int team, unsigned int seat);
int sprintf();

void draw_team_drivers_page(void)
{
    int this_driver;
    int k;
    int third_4;
    int this_next_x;
    int second_2;
    int first_6;
    int the_accumulator;
    int the_xcache;
    unsigned char this_flag;
    int inner_3;
    char this_text[252];
    int seat_index;

    seat_index = 0;
    first_6 = find_driver(page_subject, 0) - 1;
    second_2 = find_driver(page_subject, 1) - 1;
    third_4 = find_driver(page_subject, 2) - 1;
    this_flag = 0;
    the_accumulator = 0;
    if (third_4 <= 0) {
        this_flag = 1;
    }
    draw_page_background(6);
    draw_negotiation_strip();
    text_colour = 0xdc;
    draw_text(load_text(0x131), 10, 0x1a, 6);
    draw_text(load_text(0x132), 0xdf, 0x1a, 6);
    draw_text(load_text(0x133), 0x1b4, 0x19, 6);
    for (; seat_index < 3; seat_index++) {
        this_driver = first_6;
        k = 10;
        switch (seat_index) {
        case 1:
            this_driver = second_2;
            k = 0xdf;
            break;
        case 2:
            this_driver = third_4;
            k = 0x1b4;
            break;
        }
        text_colour = 0xdc;
        draw_text(load_text(0x18e4), k, 0xbb, 6);
        text_colour = 100;
        draw_text(load_text(0x18e5), k, 0x3c, 0);
        draw_text(load_text(0x18e6), k, 0x4b, 0);
        draw_text(load_text(0x18e7), k, 0x5a, 0);
        draw_text(load_text(0x18e8), k, 0x69, 0);
        draw_text(load_text(0x18e9), k, 0x78, 0);
        draw_text(load_text(0x18ea), k, 0x87, 0);
        draw_text(load_text(0x18eb), k, 0x96, 0);
        draw_text(load_text(0x18ec), k, 0xa5, 0);
        text_colour = 0xdc;
        draw_text(load_text(0x18ed), k, 0x12e, 6);
        text_colour = 100;
        draw_text(load_text(0x18ee), k, 0x140, 0);
        draw_text(load_text(0x18ef), k, 0x14f, 0);
        draw_text(load_text(0x18f0), k, 0x15e, 0);
        draw_text(load_text(0x18f1), k, 0x16d, 0);
        text_colour = 0xdc;
        sprintf(this_text, load_text(0x2780), (short)current_year + 1);
        the_xcache = page_controls[seat_index + 4].right + 3;
        draw_text(this_text, the_xcache, 0x183, 0);
        text_colour = 0xb;
        draw_signed_driver(page_subject, seat_index, 0);
        if (this_driver < 0) {
            draw_text(load_text(0x18f2), k, 0x2d, 6);
        }
        else {
            text_colour = 100;
            draw_text(load_text(0x18f3), k, 0xcd, 0);
            draw_text(load_text(0x18f4), k, 0xdc, 0);
            draw_text(load_text(0x18f5), k, 0xeb, 0);
            draw_text(load_text(0x18f6), k, 0xfa, 0);
            draw_text(load_text(0x18f7), k, 0x109, 0);
            draw_text(load_text(0x18f8), k, 0x118, 0);
            draw_text(load_text(0x18f9), k + 0x69, 0xcd, 0);
            draw_text(load_text(0x18fa), k + 0x69, 0xdc, 0);
            draw_text(load_text(0x18fb), k + 0x69, 0xeb, 0);
            draw_text(load_text(0x18fc), k + 0x69, 0xfa, 0);
            draw_text(load_text(0x18fd), k + 0x69, 0x109, 0);
            draw_text(load_text(0x18fe), k + 0x69, 0x118, 0);
            k = k + 8;
            for (inner_3 = 0; inner_3 < 6; inner_3++) {
                if (4 < (char)(&drivers[this_driver].character)[inner_3]) {
                    (&drivers[this_driver].character)[inner_3] = 4;
                }
                if (4 < (char)(&drivers[this_driver].character)[inner_3 + 6]) {
                    (&drivers[this_driver].character)[inner_3 + 6] = 4;
                }
                draw_text(short_rating_bars[(char)(&drivers[this_driver].character)[inner_3]],
                    k + 0x12, inner_3 * 0xf + 0xcd, 0);
                draw_text(short_rating_bars[(char)(&drivers[this_driver].character)[inner_3 + 6]],
                    k + 0x76, inner_3 * 0xf + 0xcd, 0);
            }
            text_colour = 0xb;
            k = k - 8;
            draw_text(driver_name(this_driver), k, 0x2d, 5);
            draw_number(drivers[this_driver].age, k + 0x1e, 0x3a, 3);
            if (drivers[this_driver].absence_races != 0) {
                if (drivers[this_driver].absence_cause != 0) {
                    draw_text(load_text(0x235e), k + 0x32, 0x3a, 3);
                }
                else {
                    draw_text(load_text(0x23b3), k + 0x32, 0x3a, 3);
                }
            }
            draw_number(drivers[this_driver].races, k + 0x5f, 0x49, 3);
            draw_number(drivers[this_driver].wins, k + 0x5f, 0x58, 3);
            draw_number(drivers[this_driver].points, k + 0x5f, 0x67, 3);
            draw_number(drivers[this_driver].poles, k + 0x5f, 0x76, 3);
            draw_number(drivers[this_driver].fastest_laps, k + 0x5f, 0x85, 3);
            draw_number(drivers[this_driver].points_finishes, k + 0x5f, 0x94, 3);
            draw_number(drivers[this_driver].championships, k + 0x82, 0xa3, 3);
            draw_driver_salary(this_driver, k + 0x78, 0x140, 0);
            the_accumulator = the_accumulator + (unsigned int)drivers[this_driver].salary;
            this_next_x = draw_number(drivers[this_driver].contract_races_left, k + 0x78, 0x14f, 0);
            this_next_x = draw_text("/", this_next_x, 0x14f, 0);
            draw_number(drivers[this_driver].contract_races, this_next_x, 0x14f, 0);
            if (drivers[this_driver].race_bonus != 0) {
                draw_grouped_number(drivers[this_driver].race_bonus, k + 0x78, 0x15e, 0);
            }
            else {
                draw_text(load_text(0x2672), k + 0x78, 0x15e, 0);
            }
            if (drivers[this_driver].championship_bonus != 0) {
                draw_grouped_number(drivers[this_driver].championship_bonus, k + 0x78, 0x16d, 0);
            }
            else {
                draw_text(load_text(0x2672), k + 0x78, 0x16d, 0);
            }
            load_helmet(this_driver);
            draw_picture(0, k + 0x82, 0x2d, 0x40, 0x40, scratch_buffer);
            draw_picture(drivers[this_driver].country, k + 0x82, 0x73, 0x40, 0x20, graphics_buffer);
        }
    }
}
