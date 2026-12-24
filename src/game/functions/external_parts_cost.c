/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00454e70.

#include "part.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);

int external_parts_cost(unsigned int team)
{
    int saved_a;
    int this_total;
    int the_call_result;
    int saved_2;
    int the_outer;

    the_outer = 0xb;
    saved_a = page_choice_1;
    saved_2 = page_choice_2;
    this_total = 0;
    page_choice_1 = team;
    for (; the_outer < 0x13; the_outer = the_outer + 1) {
        for (page_choice_2 = 0; (int)page_choice_2 < 3; page_choice_2 = page_choice_2 + 1) {
            the_call_result = fitted_part(page_choice_1, page_choice_2, the_outer, 0, 2);
            this_total = this_total + parts[the_outer * 0x10 + the_call_result].cost;
        }
    }
    page_choice_1 = saved_a;
    page_choice_2 = saved_2;
    return this_total;
}
