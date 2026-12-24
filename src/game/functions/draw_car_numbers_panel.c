/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005122f0.

#include "car.h"
#include "team.h"

extern short car_count;
extern char team_names;
int draw_panel_text();
unsigned char * driver_name(int driver);
unsigned int compare_unsigned();
int car_number(int car);
int qsort();
int sprintf();

void draw_car_numbers_panel(void)
{
    int i;
    int the_count;
    int car_a;
    int the_row;
    int n;
    char the_text[8];
    unsigned char the_records[236];

    car_a = 0;
    the_count = 0;
    n = 0x24;
    i = 0x17;
    for (; car_a < car_count; car_a = car_a + 1) {
        if ((cars[car_a].status < STATUS_NOT_RUNNING) && (car_a >= 0)) {
            *(unsigned int *)(the_records + the_count * 6) = car_number(car_a);
            the_records[the_count * 6 + 4] = (unsigned char)car_a;
            the_count = the_count + 1;
        }
    }
    qsort(the_records, the_count, 6, (void *)compare_unsigned);
    for (the_row = 0; the_row < the_count; the_row = the_row + 1) {
        car_a = (unsigned int)the_records[the_row * 6 + 4];
        sprintf(the_text, "%d", car_number(car_a));
        draw_panel_text(the_text, i, n, 0, 0xb);
        draw_panel_text(driver_name((int)cars[car_a].driver), i + 0x19,
            n, 0, 0xdc);
        draw_panel_text(&team_names +
            (unsigned int)teams[cars[car_a].team].name * 0x14,
            i + 0x8c, n, 0, 0xb);
        n = n + 0x10;
        if (n >= 0x119) {
            i = 0xf0;
            n = 0x24;
        }
    }
}
