/* Replaces src/game/functions/promote_assistant.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the kind of staff,
 * when it is none of the four.
 */
#include "staff.h"



extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;

int promote_assistant(int role, int person)
{
    int candidate_3;
    int assistant_8;
    int seasons_without_team;
    int person_index;

    candidate_3 = 4;
    seasons_without_team = 0;
    person_index = person;
    for (; candidate_3 >= 0; candidate_3--) {
        switch (role) {
        case 4:
            if (designers[person_index].assistants[candidate_3] > 0) {
                assistant_8 = candidate_3;
                candidate_3 = -1;
            }
            break;
        case 5:
            if (engineers[person_index].assistants[candidate_3] > 0) {
                assistant_8 = candidate_3;
                candidate_3 = -1;
            }
            break;
        case 6:
            if (mechanics[person_index].assistants[candidate_3] > 0) {
                assistant_8 = candidate_3;
                candidate_3 = -1;
            }
            break;
        case 7:
            if (commercial_managers[person_index].assistants[candidate_3] > 0) {
                assistant_8 = candidate_3;
                candidate_3 = -1;
            }
            break;
        }
    }
    switch (role) {
    case 4:
        assistant_8 = 0;
        seasons_without_team = 0;
        designers[person_index].assistants[assistant_8]--;
        for (candidate_3 = 0; candidate_3 < 0x20; candidate_3++) {
            if (designers[candidate_3].team == 0xd && designers[candidate_3].seasons_without_team >= seasons_without_team) {
                assistant_8 = candidate_3;
                seasons_without_team = designers[candidate_3].seasons_without_team;
            }
        }
        return assistant_8;
    case 5:
        assistant_8 = 0;
        seasons_without_team = 0;
        engineers[person_index].assistants[assistant_8]--;
        for (candidate_3 = 0; candidate_3 < 0x20; candidate_3++) {
            if (engineers[candidate_3].team == 0xd && engineers[candidate_3].seasons_without_team >= seasons_without_team) {
                assistant_8 = candidate_3;
                seasons_without_team = engineers[candidate_3].seasons_without_team;
            }
        }
        return assistant_8;
    case 6:
        assistant_8 = 0;
        seasons_without_team = 0;
        mechanics[person_index].assistants[assistant_8]--;
        for (candidate_3 = 0; candidate_3 < 0x20; candidate_3++) {
            if (mechanics[candidate_3].team == 0xd && mechanics[candidate_3].seasons_without_team >= seasons_without_team) {
                assistant_8 = candidate_3;
                seasons_without_team = mechanics[candidate_3].seasons_without_team;
            }
        }
        return assistant_8;
    case 7:
        assistant_8 = 0;
        seasons_without_team = 0;
        commercial_managers[person_index].assistants[assistant_8]--;
        for (candidate_3 = 0; candidate_3 < 0x20; candidate_3++) {
            if (commercial_managers[candidate_3].team == 0xd && commercial_managers[candidate_3].seasons_without_team >= seasons_without_team) {
                assistant_8 = candidate_3;
                seasons_without_team = commercial_managers[candidate_3].seasons_without_team;
            }
        }
        return assistant_8;
    }
    return role;
}
