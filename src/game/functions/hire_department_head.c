/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00423b40.
//
// (&the_assistant)[0] adds no code. The exact code loads the_assistant before old_head here and after it for the
// other three kinds of staff. Signs, element types and orders of the declarations change all four or none.

#include "staff.h"
#include "team.h"

int limit_unemployed_staff(unsigned int role, int person);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);

void hire_department_head(int role, int person, int team, unsigned int salary, unsigned int contract_length,
    unsigned int race_bonus, unsigned int championship_bonus)
{
    unsigned int assistant_salary_7;
    int old_head;
    int assistants_3;
    int this_cached;
    int the_assistant;

    old_head = find_designer(team);
    this_cached = designers[person].team;
    switch(role) {
    case 4:
        designers[old_head].last_team = designers[old_head].team;
        designers[person].last_team = designers[person].team;
        designers[old_head].contract_length = 1;
        designers[old_head].team = designers[person].team;
        designers[person].team = (unsigned char)team;
        designers[person].salary = salary;
        designers[person].contract_length = contract_length;
        designers[person].contract_left = (unsigned char)contract_length;
        designers[person].race_bonus = race_bonus;
        designers[person].championship_bonus = championship_bonus;
        for (the_assistant = 0; the_assistant < 5; the_assistant = the_assistant + 1) {
            assistants_3 = designers[old_head].assistants[the_assistant];
            assistant_salary_7 = designers[old_head].assistant_salary[the_assistant];
            designers[old_head].assistants[the_assistant] = designers[person].assistants[the_assistant];
            designers[old_head].assistant_salary[the_assistant] = designers[person].assistant_salary[the_assistant];
            designers[person].assistants[the_assistant] = assistants_3;
            designers[person].assistant_salary[the_assistant] = assistant_salary_7;
        }
        teams[team].staff_talks[0][person] = 0;
        limit_unemployed_staff(role, old_head);
        break;
    case 5:
        old_head = find_engineer(team);
        this_cached = engineers[person].team;
        engineers[old_head].last_team = engineers[old_head].team;
        engineers[person].last_team = engineers[person].team;
        engineers[old_head].contract_length = 1;
        engineers[old_head].team = engineers[person].team;
        engineers[person].team = (unsigned char)team;
        engineers[person].salary = salary;
        engineers[person].contract_length = contract_length;
        engineers[person].race_bonus = race_bonus;
        engineers[person].championship_bonus = championship_bonus;
        for (the_assistant = 0; the_assistant < 5; the_assistant = the_assistant + 1) {
            assistants_3 = engineers[old_head].assistants[the_assistant];
            assistant_salary_7 = engineers[old_head].assistant_salary[the_assistant];
            engineers[old_head].assistants[the_assistant] = engineers[person].assistants[the_assistant];
            engineers[old_head].assistant_salary[the_assistant] = engineers[person].assistant_salary[the_assistant];
            engineers[person].assistants[the_assistant] = assistants_3;
            engineers[person].assistant_salary[the_assistant] = assistant_salary_7;
        }
        teams[team].staff_talks[2][person] = 0;
        limit_unemployed_staff(role, old_head);
        break;
    case 6:
        old_head = find_mechanic(team);
        this_cached = mechanics[person].team;
        mechanics[old_head].last_team = mechanics[old_head].team;
        mechanics[person].last_team = mechanics[person].team;
        mechanics[old_head].contract_length = 1;
        mechanics[old_head].team = mechanics[person].team;
        mechanics[person].team = (unsigned char)team;
        mechanics[person].salary = salary;
        mechanics[person].contract_length = contract_length;
        mechanics[person].race_bonus = race_bonus;
        mechanics[person].championship_bonus = championship_bonus;
        for (the_assistant = 0; the_assistant < 5; the_assistant = the_assistant + 1) {
            assistants_3 = mechanics[old_head].assistants[the_assistant];
            assistant_salary_7 = mechanics[old_head].assistant_salary[the_assistant];
            mechanics[old_head].assistants[the_assistant] = mechanics[person].assistants[the_assistant];
            mechanics[old_head].assistant_salary[the_assistant] = mechanics[person].assistant_salary[the_assistant];
            mechanics[person].assistants[the_assistant] = assistants_3;
            mechanics[person].assistant_salary[the_assistant] = assistant_salary_7;
        }
        teams[team].staff_talks[1][person] = 0;
        limit_unemployed_staff(role, old_head);
        break;
    case 7:
        old_head = find_commercial_manager(team);
        this_cached = commercial_managers[person].team;
        commercial_managers[old_head].last_team = commercial_managers[old_head].team;
        commercial_managers[person].last_team = commercial_managers[person].team;
        commercial_managers[old_head].contract_length = 1;
        commercial_managers[old_head].team = commercial_managers[person].team;
        commercial_managers[person].team = (unsigned char)team;
        commercial_managers[person].salary = salary;
        commercial_managers[person].contract_length = contract_length;
        commercial_managers[person].commission = (unsigned char)race_bonus;
        for (the_assistant = 0; the_assistant < 5; the_assistant = the_assistant + 1) {
            assistants_3 = commercial_managers[old_head].assistants[(&the_assistant)[0]];
            assistant_salary_7 = commercial_managers[old_head].assistant_salary[(&the_assistant)[0]];
            commercial_managers[old_head].assistants[(&the_assistant)[0]] = commercial_managers[person].assistants[the_assistant];
            commercial_managers[old_head].assistant_salary[(&the_assistant)[0]] = commercial_managers[person].assistant_salary[the_assistant];
            commercial_managers[person].assistants[the_assistant] = assistants_3;
            commercial_managers[person].assistant_salary[the_assistant] = assistant_salary_7;
        }
        teams[team].staff_talks[3][person] = 0;
        limit_unemployed_staff(role, old_head);
        break;
    }
    teams[team].contracts[role - 4].person = 0x21;
}
