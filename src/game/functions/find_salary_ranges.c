/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041e2a0.

#include "staff.h"
#include "team.h"

extern int sponsor_order[];
extern char staff_kind;

void find_salary_ranges(void)
{
    int this_value2;
    int max2_8;
    int level_2;
    int this_min2;
    int the_inner;
    int out_2;
    int this_min1;
    int other_team;
    int the_value;
    int max1_k;

    out_2 = 0;
    for (level_2 = 0; level_2 < 7; level_2 = level_2 + 1) {
        this_min1 = 999999;
        this_min2 = 0x7f;
        max1_k = 0;
        max2_8 = 0;
        for (the_inner = 0; the_inner < 0x20; the_inner = the_inner + 1) {
            switch(staff_kind) {
            case 4:
                if (level_2 < 5) {
                    the_value = designers[the_inner].assistant_salary[level_2];
                    this_value2 = (int)designers[the_inner].assistants[level_2];
                }
                else if (level_2 == 5) {
                    the_value = designers[the_inner].salary;
                    this_value2 = designers[the_inner].race_bonus;
                }
                else {
                    the_value = designers[the_inner].contract_length;
                    this_value2 = designers[the_inner].championship_bonus;
                }
                break;
            case 5:
                if (level_2 < 5) {
                    the_value = engineers[the_inner].assistant_salary[level_2];
                    this_value2 = (int)engineers[the_inner].assistants[level_2];
                }
                else if (level_2 == 5) {
                    the_value = engineers[the_inner].salary;
                    this_value2 = engineers[the_inner].race_bonus;
                }
                else {
                    the_value = engineers[the_inner].contract_length;
                    this_value2 = engineers[the_inner].championship_bonus;
                }
                break;
            case 6:
                if (level_2 < 5) {
                    the_value = mechanics[the_inner].assistant_salary[level_2];
                    this_value2 = (int)mechanics[the_inner].assistants[level_2];
                }
                else if (level_2 == 5) {
                    the_value = mechanics[the_inner].salary;
                    this_value2 = mechanics[the_inner].race_bonus;
                }
                else {
                    the_value = mechanics[the_inner].contract_length;
                    this_value2 = mechanics[the_inner].championship_bonus;
                }
                break;
            case 7:
                other_team = (int)commercial_managers[the_inner].team;
                if (level_2 < 5) {
                    the_value = commercial_managers[the_inner].assistant_salary[level_2];
                    this_value2 = (int)commercial_managers[the_inner].assistants[level_2];
                }
                else if ((level_2 == 5) && (other_team < 0xd)) {
                    the_value = commercial_managers[the_inner].salary;
                    commercial_managers[the_inner].race_bonus =
                        ((unsigned int)commercial_managers[the_inner].commission *
                        teams[other_team].sponsor_income) / 100;
                    this_value2 = commercial_managers[the_inner].race_bonus;
                }
                else if (other_team < 0xd) {
                    the_value = commercial_managers[the_inner].contract_length;
                    commercial_managers[the_inner].championship_bonus =
                        ((unsigned int)commercial_managers[the_inner].commission *
                        teams[other_team].sponsor_income) / 100;
                    this_value2 = commercial_managers[the_inner].championship_bonus;
                }
            default:
                break;
            }
            if (the_value < this_min1) {
                this_min1 = the_value;
            }
            if (max1_k < the_value) {
                max1_k = the_value;
            }
            if (this_value2 < this_min2) {
                this_min2 = this_value2;
            }
            if (max2_8 < this_value2) {
                max2_8 = this_value2;
            }
        }
        sponsor_order[out_2] = this_min1;
        out_2++;
        sponsor_order[out_2] = max1_k;
        out_2++;
        sponsor_order[out_2] = max1_k - this_min1;
        out_2++;
        sponsor_order[out_2] = this_min2;
        out_2++;
        sponsor_order[out_2] = max2_8;
        out_2++;
        sponsor_order[out_2] = max2_8 - this_min2;
        out_2++;
    }
}
