/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a7350.

#include "transport.h"
#include "staff.h"

extern int unused_0;
extern unsigned int page_choice_1;
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);

void share_out_staff(void)
{
    int this_inner = 0;
    int the_outer = 0;
    int the_result;
    int the_values[6] = {1, 0, 0, 0, 0, 0};
    int remaining_9;
    int the_current;

    for (; the_outer < 3; the_outer = the_outer + 1) {
        switch (the_outer) {
        case 0:
            the_result = find_designer(page_choice_1);
            the_values[1] = (int)designers[the_result].assistants[4];
            the_values[2] = (int)designers[the_result].assistants[3];
            the_values[3] = (int)designers[the_result].assistants[2];
            the_values[4] = (int)designers[the_result].assistants[1];
            the_values[5] = (int)designers[the_result].assistants[0];
            break;
        case 1:
            the_result = find_engineer(page_choice_1);
            the_values[1] = (int)engineers[the_result].assistants[4];
            the_values[2] = (int)engineers[the_result].assistants[3];
            the_values[3] = (int)engineers[the_result].assistants[2];
            the_values[4] = (int)engineers[the_result].assistants[1];
            the_values[5] = (int)engineers[the_result].assistants[0];
            break;
        case 2:
            the_result = find_mechanic(page_choice_1);
            the_values[1] = (int)mechanics[the_result].assistants[4];
            the_values[2] = (int)mechanics[the_result].assistants[3];
            the_values[3] = (int)mechanics[the_result].assistants[2];
            the_values[4] = (int)mechanics[the_result].assistants[1];
            the_values[5] = (int)mechanics[the_result].assistants[0];
            break;
        }
        remaining_9 = (int)team_transport[page_choice_1].taken[the_outer];
        for (this_inner = 0; this_inner < 6; this_inner = this_inner + 1) {
            the_current = the_values[this_inner];
            if (the_current > remaining_9) {
                the_current = remaining_9;
            }
            remaining_9 -= the_current;
            team_transport[page_choice_1].staff[the_outer][this_inner] = the_current;
        }
    }
}
