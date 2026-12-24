/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047de60.

#include "team.h"

extern int goods_values[];
extern unsigned char goods_licence_races[];
extern int merchandise_income();

int licence_is_not_needed(int team, int goods)
{
    int position_a;
    int income_limit;
    int licence_income;
    int result_n;
    int whole_income;

    position_a = teams[team].position;
    licence_income = goods_licence_races[goods] * goods_values[goods] * 0x3e8;
    whole_income = licence_income + merchandise_income(team);
    if (position_a < 3) {
        income_limit = 5;
    }
    else {
        if (position_a < 6) {
            income_limit = 4;
        }
        else {
            if (position_a < 0xa) {
                income_limit = 2;
            }
            else {
                if (position_a < 0xc) {
                    income_limit = 1;
                }
                else {
                    income_limit = 0;
                }
            }
        }
    }
    if ((unsigned int)(income_limit * 0x186a0) > whole_income) {
        result_n = 0;
    }
    else {
        result_n = 1;
    }
    return result_n;
}
