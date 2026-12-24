/* Replaces src/game/functions/team_in_position.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the position of the
 * last team, when no team has the position.
 */
#include "team.h"

int team_in_position(int position)
{
    int team;

    for (team = 0; team < 0xd; team++) {
        if (teams[team].position == position) {
            return team;
        }
    }
    return teams[0xc].position;
}
