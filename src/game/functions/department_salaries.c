/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041a3d0.

#include "staff.h"

int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);

int department_salaries(unsigned int team, unsigned int role)
{
    int this_salary;
    int person;
    int the_assistant;

    switch(role) {
    case 4:
        person = find_designer(team);
        this_salary = designers[person].salary;
        break;
    case 5:
        person = find_engineer(team);
        this_salary = *(int *)(&(unsigned char)engineers[0].salary + person * 0x4c);
        break;
    case 6:
        person = find_mechanic(team);
        this_salary = mechanics[person].salary;
        break;
    case 7:
        person = find_commercial_manager(team);
        this_salary = commercial_managers[person].salary;
        break;
    }
    for (the_assistant = 0; the_assistant < 5; the_assistant = 1 + the_assistant) {
        switch(role) {
        case 4:
            this_salary = this_salary + (int)designers[person].assistants[the_assistant] *
                designers[person].assistant_salary[the_assistant];
            break;
        case 5:
            this_salary = this_salary + (int)*(short *)(&(unsigned char)engineers[0].assistants[0] + the_assistant * 2 + person * 0x4c) *
                engineers[person].assistant_salary[the_assistant];
            break;
        case 6:
            this_salary = this_salary + (int)mechanics[person].assistants[the_assistant] *
                mechanics[person].assistant_salary[the_assistant];
            break;
        case 7:
            this_salary = this_salary + (int)commercial_managers[person].assistants[the_assistant] *
                commercial_managers[person].assistant_salary[the_assistant];
            break;
        }
    }
    return this_salary;
}
