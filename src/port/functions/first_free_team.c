/* Replaces src/game/functions/first_free_team.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the result of strcmp,
 * when every team is taken.
 */
#include "network.h"

extern char short_team_names[];
int strcmp();

int first_free_team()
{
    int i;
    int j;

    for (j = 0; j < 0xd; j++) {
        for (i = 0; i < 4; i++) {
            if (strcmp((char *)link_machines[i].name + 0x18, &short_team_names[j * 10]) == 0) {
                break;
            }
        }
        if (i == 4) {
            return j;
        }
    }
    return 0;
}
