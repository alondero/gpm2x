/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041fa00.

#include "staff.h"

extern short invented_name_number;
extern char designer_names;
extern char engineer_names;
extern char mechanic_names;
extern char commercial_manager_names;
extern char invented_names;
extern short player_team;
extern char staff_kind;
int next_invented_name(void);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int rand();
int strcpy();

void invent_replacement(void)
{
    int person;

    switch(staff_kind) {
    case 4:
        person = find_designer((int)player_team);
        designers[32].age = (short)((rand() * 0x14) / 0x7fff + 0x14);
        designers[32].id = 0x20;
        designers[32].salary = designers[person].assistant_salary[4];
        designers[32].race_bonus = designers[person].race_bonus;
        designers[32].championship_bonus = designers[person].championship_bonus;
        designers[32].ability = (unsigned char)((rand() << 2) / 0x7fff);
        designers[32].contract_length = 1;
        next_invented_name();
        strcpy(&designer_names + 0x280, &invented_names + invented_name_number * 0x14);
        break;
    case 5:
        person = find_engineer((int)player_team);
        engineers[32].age = (short)((rand() * 0x14) / 0x7fff + 0x14);
        engineers[32].id = 0x20;
        engineers[32].salary = engineers[person].assistant_salary[4];
        engineers[32].race_bonus = engineers[person].race_bonus;
        engineers[32].championship_bonus = engineers[person].championship_bonus;
        engineers[32].ability = (unsigned char)((rand() << 2) / 0x7fff);
        engineers[32].contract_length = 1;
        next_invented_name();
        strcpy(&engineer_names + 0x280, &invented_names + invented_name_number * 0x14);
        break;
    case 6:
        person = find_mechanic((int)player_team);
        mechanics[32].age = (short)((rand() * 0x14) / 0x7fff + 0x14);
        mechanics[32].id = 0x20;
        mechanics[32].salary = mechanics[person].assistant_salary[4];
        mechanics[32].race_bonus = mechanics[person].race_bonus;
        mechanics[32].championship_bonus = mechanics[person].championship_bonus;
        mechanics[32].ability = (unsigned char)((rand() << 2) / 0x7fff);
        mechanics[32].contract_length = 1;
        next_invented_name();
        strcpy(&mechanic_names + 0x280, &invented_names + invented_name_number * 0x14);
        break;
    case 7:
        person = find_commercial_manager((int)player_team);
        commercial_managers[32].age = (short)((rand() * 0x14) / 0x7fff + 0x14);
        commercial_managers[32].id = 0x20;
        commercial_managers[32].salary = commercial_managers[person].assistant_salary[4];
        commercial_managers[32].race_bonus = commercial_managers[person].race_bonus;
        commercial_managers[32].championship_bonus = commercial_managers[person].championship_bonus;
        commercial_managers[32].commission = 1;
        commercial_managers[32].ability = (unsigned char)((rand() << 2) / 0x7fff);
        commercial_managers[32].contract_length = 1;
        next_invented_name();
        strcpy(&commercial_manager_names + 0x280, &invented_names + invented_name_number * 0x14);
        break;
    }
}
