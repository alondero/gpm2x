/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041e0c0.

#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();

int assistants_salaries(int team, int kind)
{
    int assistant;
    int result_2;
    int person;

    person = find_designer(team);
    assistant = 0;
    result_2 = 0;
    switch (kind) {
    case 5:
        person = find_engineer(team);
        break;
    case 6:
        person = find_mechanic(team);
        break;
    case 7:
        person = find_commercial_manager(team);
        break;
    }
    for (; assistant < 5; assistant++) {
        switch (kind) {
        case 4:
            result_2 += designers[person].assistants[assistant] * designers[person].assistant_salary[assistant];
            break;
        case 5:
            result_2 += engineers[person].assistants[assistant] * engineers[person].assistant_salary[assistant];
            break;
        case 6:
            result_2 += ((int *)(mechanics[person].assistant_salary))[assistant] * mechanics[person].assistants[assistant];
            break;
        case 7:
            result_2 += commercial_managers[person].assistants[assistant] * commercial_managers[person].assistant_salary[assistant];
            break;
        }
    }
    return result_2;
}
