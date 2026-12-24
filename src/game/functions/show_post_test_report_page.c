/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051fc00.

#include "testing.h"
#include "track.h"
#include "driver.h"

extern unsigned char test_is_under_way;
int no_key_action(void);
int find_driver(unsigned int team, unsigned int seat);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int play_music(int tune);
int draw_post_test_report_page(void);
int post_test_report_page_action(void);
int rand();

void show_post_test_report_page(void)
{
    unsigned int the_hour_carry;
    int the_loop;
    unsigned int this_count;
    unsigned int other_seat;
    unsigned int fraction_5;
    int driver_a;
    unsigned int count;

    the_loop = 0;
    the_hour_carry = 0;
    test_is_under_way = 0;
    this_count = (unsigned int)session_track.fastest_lap_minutes;
    count = (unsigned int)session_track.fastest_lap_seconds;
    fraction_5 = (unsigned int)session_track.fastest_lap_fraction;
    for (; the_loop < 4; the_loop = the_loop + 1) {
        if (test_results[the_loop].minutes == 9999) {
            fraction_5 = fraction_5 + (rand() * 2000) / 0x7fff;
            while ((int)fraction_5 >= 1000) {
                fraction_5 = fraction_5 - 1000;
                count = count + 1;
                if (count == 0x3c) {
                    count = 0;
                    this_count = this_count + 1;
                    if (this_count == 0x3c) {
                        this_count = 0;
                        the_hour_carry = the_hour_carry + 1;
                    }
                }
            }
            if ((rand() * 10) / 0x7fff == 0) {
                count = count - 1;
            }
            test_results[the_loop].minutes = (short)this_count;
            test_results[the_loop].seconds = (short)count;
            test_results[the_loop].fraction = (short)fraction_5;
            other_seat = (unsigned int)((rand() << 2) / 0x7fff == 0);
            driver_a = find_driver(test_results[the_loop].team, other_seat) - 1;
            if (drivers[driver_a].absence_races != 0) {
                driver_a = find_driver(test_results[the_loop].team, 1 - other_seat) - 1;
            }
            test_results[the_loop].driver = (unsigned char)driver_a;
        }
    }
    play_music(0x22, 0);
    open_page((void *)draw_post_test_report_page, (void *)post_test_report_page_action, (void *)no_key_action);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
