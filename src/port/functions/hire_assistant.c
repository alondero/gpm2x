/* Replaces src/game/functions/hire_assistant.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
#include "staff.h"

int promote_assistant(int role, int person);

int hire_assistant(unsigned int role, int person)
{
    switch(role) {
    case 4:
        designers[person].assistants[0]++;
        break;
    case 5:
        engineers[person].assistants[0]++;
        break;
    case 6:
        mechanics[person].assistants[0]++;
        break;
    case 7:
        commercial_managers[person].assistants[0]++;
        break;
    }
    return promote_assistant(role, person);
}
