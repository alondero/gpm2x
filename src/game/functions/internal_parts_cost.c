/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00454da0.

#include "part.h"

extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);

int internal_parts_cost(unsigned int team)
{
    int the_save994;
    int this_sum;
    int save99c_l;
    int the_save998;
    int the_helper;
    int the_counter;

    the_counter = 0;
    the_save994 = page_choice_1;
    the_save998 = page_choice_2;
    save99c_l = page_choice_3;
    this_sum = 0;
    page_choice_1 = team;
    for (; the_counter <= 7; the_counter = the_counter + 1) {
        for (page_choice_2 = 0; page_choice_2 < 3; page_choice_2 = page_choice_2 + 1) {
            the_helper = fitted_part(page_choice_1, page_choice_2, the_counter, 0, 2);
            this_sum = this_sum + parts[the_counter * 0x10 + the_helper].cost;
        }
    }
    page_choice_1 = the_save994;
    page_choice_2 = the_save998;
    page_choice_3 = save99c_l;
    return this_sum;
}
