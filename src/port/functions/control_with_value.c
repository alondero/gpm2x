/* Replaces src/game/functions/control_with_value.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the number of
 * controls, when none has the value.
 */
#include "control.h"

extern int control_count[];

int control_with_value(int value)
{
    int control;

    control = 0;
    for (; control_count[0] > control; control++) {
        if (page_controls[control].value == value) {
            return control;
        }
    }
    return control;
}
