/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042ace0.

#include "driver.h"

extern int draw_grouped_number();
extern int draw_text();
extern int draw_money();

int draw_driver_salary(int driver, int x, int y, int with_currency)
{
    if (drivers[driver].pays_to_drive != 0) {
        x = draw_text("(", x, y, 0);
        if (with_currency != 0) {
            x = draw_money("", drivers[driver].salary, x, y, 0);
        }
        else {
            x = draw_grouped_number(drivers[driver].salary, x, y, 0);
        }
        return draw_text(")", x, y, 0);
    }
    else {
        if (with_currency != 0) {
            x = draw_money("", drivers[driver].salary, x, y, 0);
        }
        else {
            x = draw_grouped_number(drivers[driver].salary, x, y, 0);
        }
        return x;
    }
}
