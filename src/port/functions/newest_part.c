/* Replaces src/game/functions/newest_part.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the number of the last
 * part, when the team owns all sixteen.
 */
#include "team.h"

int newest_part(int team, int component)
{
    unsigned char *the_ptr;
    int the_count;

    the_count = 0;
    the_ptr = teams[team].part_owned[component];
    for (; the_count < 0x10; the_count++) {
        if (*the_ptr++ == 0x10) {
            return the_count - 1;
        }
    }
    return the_ptr[-1];
}
