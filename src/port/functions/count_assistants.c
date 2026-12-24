/* Replaces src/game/functions/count_assistants.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the kind of staff,
 * when it is none of the four.
 */
#include "staff.h"

extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();

int count_assistants(int team, int role)
{
    int person;

    person = find_designer(team);
    switch (role) {
    case 4:
        return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)(designers[person].assistants[1]) + designers[person].assistants[2]) + designers[person].assistants[3]) + designers[person].assistants[4]) + designers[person].assistants[0];
    case 5:
        person = find_engineer(team);
        return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)(engineers[person].assistants[1]) + engineers[person].assistants[2]) + engineers[person].assistants[3]) + engineers[person].assistants[4]) + engineers[person].assistants[0];
    case 6:
        person = find_mechanic(team);
        return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)(mechanics[person].assistants[1]) + mechanics[person].assistants[2]) + mechanics[person].assistants[3]) + mechanics[person].assistants[4]) + mechanics[person].assistants[0];
    case 7:
        person = find_commercial_manager(team);
        return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)(commercial_managers[person].assistants[1]) + commercial_managers[person].assistants[2]) + commercial_managers[person].assistants[3]) + commercial_managers[person].assistants[4]) + commercial_managers[person].assistants[0];
    }
    return role;
}
