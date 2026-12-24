/* Replaces src/game/functions/staff_salary.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the kind of staff,
 * when it is none of the four.
 */
#include "staff.h"

unsigned int staff_salary(unsigned int kind, int person)
{
    switch(kind) {
    case 4:
        return designers[person].salary;
        break;
    case 5:
        return engineers[person].salary;
        break;
    case 6:
        return mechanics[person].salary;
        break;
    case 7:
        return commercial_managers[person].salary;
        break;
    }
    return kind;
}
