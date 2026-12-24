/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c9e00.

#include "network_state.h"
#include "text.h"
#include "staff.h"
#include "team.h"
#include "message_type.h"

extern char mechanic_names[];
extern short race_index;
extern char engineer_names[];
extern unsigned char season_number;
extern char designer_names[];
extern char commercial_manager_names[];
extern char text_buffer[];
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int count_assistants();
extern int invent_replacement();
extern int hire_assistant();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int show_message_box();
extern int trim_name();
extern int add_event();
extern int send_event();
extern int appoint_assistant();
extern int start_staff_contract();
extern int send_mail();
extern int send_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

struct team_assistants {
    int designers[5];
    int engineers[5];
    int mechanics[5];
    int managers[5];
};

void reassign_staff(void)
{
    int next_designers[14];
    int chief;
    struct {
        int team;
        int assistant;
        int leaving_managers[14];
        int count;
        int people_leaving[32];
    } the_lists;
    int next_mechanics[14];
    char trimmed_7[32];
    int next_engineers[14];
    int old_designers_j[14];
    int *next;
    int leaving_mechanics[14];
    int the_new_managers[14];
    char this_text[300];
    int the_old_engineers[14];
    struct team_assistants assistants_of[14];

    for (the_lists.team = 0; the_lists.team < 0xd; the_lists.team++) {
        for (the_lists.assistant = 0; the_lists.assistant < 5; the_lists.assistant++) {
            assistants_of[the_lists.team].designers[the_lists.assistant] = designers[find_designer(the_lists.team)].assistants[the_lists.assistant];
            assistants_of[the_lists.team].engineers[the_lists.assistant] = engineers[find_engineer(the_lists.team)].assistants[the_lists.assistant];
            assistants_of[the_lists.team].mechanics[the_lists.assistant] = mechanics[find_mechanic(the_lists.team)].assistants[the_lists.assistant];
            assistants_of[the_lists.team].managers[the_lists.assistant] = commercial_managers[find_commercial_manager(the_lists.team)].assistants[the_lists.assistant];
        }
    }
    for (the_lists.team = 0; the_lists.team < 0xd; the_lists.team++) {
        old_designers_j[the_lists.team] = -1;
        the_old_engineers[the_lists.team] = -1;
        leaving_mechanics[the_lists.team] = -1;
        the_lists.leaving_managers[the_lists.team] = -1;
        next_designers[the_lists.team] = -1;
        next_engineers[the_lists.team] = -1;
        next_mechanics[the_lists.team] = -1;
        the_new_managers[the_lists.team] = -1;
        if (teams[the_lists.team].control != 2) {
            chief = find_designer(the_lists.team);
            designers[chief].contract_left--;
            if (designers[chief].contract_left == 0) {
                old_designers_j[the_lists.team] = chief;
                if (teams[the_lists.team].contracts[0].person <= 0x20) {
                    next_designers[the_lists.team] = teams[the_lists.team].contracts[0].person;
                }
                designers[chief].team = 0xd;
            }
            else {
                next_designers[the_lists.team] = chief;
            }
            chief = find_engineer(the_lists.team);
            engineers[chief].contract_left--;
            if (engineers[chief].contract_left == 0) {
                the_old_engineers[the_lists.team] = chief;
                if (teams[the_lists.team].contracts[1].person <= 0x20) {
                    next_engineers[the_lists.team] = teams[the_lists.team].contracts[1].person;
                }
                engineers[chief].team = 0xd;
            }
            else {
                next_engineers[the_lists.team] = chief;
            }
            chief = find_mechanic(the_lists.team);
            mechanics[chief].contract_left--;
            if (mechanics[chief].contract_left == 0) {
                leaving_mechanics[the_lists.team] = chief;
                if (teams[the_lists.team].contracts[2].person <= 0x20) {
                    next_mechanics[the_lists.team] = teams[the_lists.team].contracts[2].person;
                }
                mechanics[chief].team = 0xd;
            }
            else {
                next_mechanics[the_lists.team] = chief;
            }
            chief = find_commercial_manager(the_lists.team);
            commercial_managers[chief].contract_left--;
            if (commercial_managers[chief].contract_left == 0) {
                the_lists.leaving_managers[the_lists.team] = chief;
                if (teams[the_lists.team].contracts[3].person <= 0x20) {
                    the_new_managers[the_lists.team] = teams[the_lists.team].contracts[3].person;
                }
                commercial_managers[chief].team = 0xd;
            }
            else {
                the_new_managers[the_lists.team] = chief;
            }
            teams[the_lists.team].engine_seasons--;
            if (teams[the_lists.team].engine_seasons == 0 && teams[the_lists.team].engine_races_left == 0x10) {
                send_mail(the_lists.team, 0, 0xe, 7, teams[the_lists.team].engine_seasons, -1);
                if (season_number != 9 || race_index != 0) {
                    add_event(0x13, the_lists.team, 1, -1);
                    send_event(0x13, the_lists.team, 1, -1);
                }
            }
        }
    }
    for (the_lists.team = 0; the_lists.team < 0xd; the_lists.team++) {
        next = (int *)the_lists.people_leaving;
        the_lists.count = 0;
        if (teams[the_lists.team].control != 1) {
            continue;
        }
        if (season_number != 9 || race_index != 0) {
            if (old_designers_j[the_lists.team] != -1 && next_designers[the_lists.team] == -1) {
                trim_name((int)(designer_names + designers[old_designers_j[the_lists.team]].id * 0x14), (int)trimmed_7);
                sprintf((int)this_text, load_text(0x23fd), (int)trimmed_7);
                if (network.mode == 0 && teams[the_lists.team].control == 1) {
                    show_message_box(main_window, (int)this_text, load_text(0x2201), 0);
                }
                *next = 0;
                next++;
                *next = designers[old_designers_j[the_lists.team]].id;
                next++;
                the_lists.count++;
            }
            if (the_old_engineers[the_lists.team] != -1 && next_engineers[the_lists.team] == -1) {
                trim_name((int)(engineer_names + engineers[the_old_engineers[the_lists.team]].id * 0x14), (int)trimmed_7);
                sprintf((int)this_text, load_text(0x23fe), (int)trimmed_7);
                if (network.mode == 0 && teams[the_lists.team].control == 1) {
                    show_message_box(main_window, (int)this_text, load_text(0x2201), 0);
                }
                *next = 1;
                next++;
                *next = engineers[the_old_engineers[the_lists.team]].id;
                next++;
                the_lists.count++;
            }
            if (leaving_mechanics[the_lists.team] != -1 && next_mechanics[the_lists.team] == -1) {
                trim_name((int)(mechanic_names + mechanics[leaving_mechanics[the_lists.team]].id * 0x14), (int)trimmed_7);
                sprintf((int)this_text, load_text(0x23ff), (int)trimmed_7);
                if (network.mode == 0 && teams[the_lists.team].control == 1) {
                    show_message_box(main_window, (int)this_text, load_text(0x2201), 0);
                }
                *next = 2;
                next++;
                *next = mechanics[leaving_mechanics[the_lists.team]].id;
                next++;
                the_lists.count++;
            }
            if (the_lists.leaving_managers[the_lists.team] != -1 && the_new_managers[the_lists.team] == -1) {
                trim_name((int)(commercial_manager_names + commercial_managers[the_lists.leaving_managers[the_lists.team]].id * 0x14), (int)trimmed_7);
                sprintf((int)this_text, load_text(0x2400), (int)trimmed_7);
                if (network.mode == 0 && teams[the_lists.team].control == 1) {
                    show_message_box(main_window, (int)this_text, load_text(0x2201), 0);
                }
                *next = 3;
                next++;
                *next = commercial_managers[the_lists.leaving_managers[the_lists.team]].id;
                next++;
                the_lists.count++;
            }
            if (network.mode != 0 && the_lists.team >= 0) {
                send_packet(MSG_ENDED_CONTRACTS, 0, the_lists.team, 0, (int)&the_lists.count, 0x84);
            }
        }
    }
    for (the_lists.assistant = 0; the_lists.assistant < 0xd; the_lists.assistant++) {
        if (old_designers_j[the_lists.assistant] != -1 && next_designers[the_lists.assistant] >= 0 && next_designers[the_lists.assistant] < 0x20) {
            start_staff_contract(the_lists.assistant, 4, next_designers[the_lists.assistant]);
        }
        if (the_old_engineers[the_lists.assistant] != -1 && next_engineers[the_lists.assistant] >= 0 && next_engineers[the_lists.assistant] < 0x20) {
            start_staff_contract(the_lists.assistant, 5, next_engineers[the_lists.assistant]);
        }
        if (leaving_mechanics[the_lists.assistant] != -1 && next_mechanics[the_lists.assistant] >= 0 && next_mechanics[the_lists.assistant] < 0x20) {
            start_staff_contract(the_lists.assistant, 6, next_mechanics[the_lists.assistant]);
        }
        if (the_lists.leaving_managers[the_lists.assistant] != -1 && the_new_managers[the_lists.assistant] >= 0 && the_new_managers[the_lists.assistant] < 0x20) {
            start_staff_contract(the_lists.assistant, 7, the_new_managers[the_lists.assistant]);
        }
    }
    for (the_lists.team = 0; the_lists.team < 0xd; the_lists.team++) {
        if (teams[the_lists.team].control != 2) {
            if (old_designers_j[the_lists.team] != -1) {
                if (next_designers[the_lists.team] == -1) {
                    staff_kind = 4;
                    invent_replacement();
                    chief = hire_assistant(4, 0);
                    appoint_assistant(the_lists.team, 4, chief);
                }
                if (next_designers[the_lists.team] == 0x20) {
                    chief = hire_assistant(4, 0);
                    start_staff_contract(the_lists.team, 4, chief);
                }
            }
            if (the_old_engineers[the_lists.team] != -1) {
                if (next_engineers[the_lists.team] == -1) {
                    staff_kind = 5;
                    invent_replacement();
                    chief = hire_assistant(staff_kind, 0);
                    appoint_assistant(the_lists.team, 5, chief);
                }
                if (next_engineers[the_lists.team] == 0x20) {
                    chief = hire_assistant(5, 0);
                    start_staff_contract(the_lists.team, 5, chief);
                }
            }
            if (leaving_mechanics[the_lists.team] != -1) {
                if (next_mechanics[the_lists.team] == -1) {
                    staff_kind = 6;
                    invent_replacement();
                    chief = hire_assistant(6, 0);
                    appoint_assistant(the_lists.team, 6, chief);
                }
                if (next_mechanics[the_lists.team] == 0x20) {
                    chief = hire_assistant(6, 0);
                    start_staff_contract(the_lists.team, 6, chief);
                }
            }
            if (the_lists.leaving_managers[the_lists.team] != -1) {
                if (the_new_managers[the_lists.team] == -1) {
                    staff_kind = 7;
                    invent_replacement();
                    chief = hire_assistant(7, 0);
                    appoint_assistant(the_lists.team, 7, chief);
                }
                if (the_new_managers[the_lists.team] == 0x20) {
                    chief = hire_assistant(7, 0);
                    start_staff_contract(the_lists.team, 7, chief);
                }
            }
        }
    }
    for (the_lists.team = 0; the_lists.team < 0xd; the_lists.team++) {
        for (the_lists.assistant = 0; the_lists.assistant < 5; the_lists.assistant++) {
            designers[find_designer(the_lists.team)].assistants[the_lists.assistant] = assistants_of[the_lists.team].designers[the_lists.assistant];
            engineers[find_engineer(the_lists.team)].assistants[the_lists.assistant] = assistants_of[the_lists.team].engineers[the_lists.assistant];
            mechanics[find_mechanic(the_lists.team)].assistants[the_lists.assistant] = assistants_of[the_lists.team].mechanics[the_lists.assistant];
            commercial_managers[find_commercial_manager(the_lists.team)].assistants[the_lists.assistant] = assistants_of[the_lists.team].managers[the_lists.assistant];
        }
    }
    for (the_lists.team = 0; the_lists.team < 0xd; the_lists.team++) {
        if (teams[the_lists.team].control != 2) {
            chief = find_designer(the_lists.team);
            if (designers[chief].contract_left == 1) {
                teams[the_lists.team].contracts[0].person = 0x21;
            }
            chief = find_engineer(the_lists.team);
            if (engineers[chief].contract_left == 1) {
                teams[the_lists.team].contracts[1].person = 0x21;
            }
            chief = find_mechanic(the_lists.team);
            if (mechanics[chief].contract_left == 1) {
                teams[the_lists.team].contracts[2].person = 0x21;
            }
            chief = find_commercial_manager(the_lists.team);
            if (commercial_managers[chief].contract_left == 1) {
                teams[the_lists.team].contracts[3].person = 0x21;
            }
        }
    }
    for (the_lists.team = 0; the_lists.team < 0xd; the_lists.team++) {
        if (teams[the_lists.team].control != 2) {
            if ((next_designers[the_lists.team] == -1 || next_designers[the_lists.team] == 0x20) && count_assistants(the_lists.team, 4) > 1) {
                for (the_lists.assistant = 4; the_lists.assistant >= 0; the_lists.assistant--) {
                    if (designers[find_designer(the_lists.team)].assistants[the_lists.assistant] != 0) {
                        designers[find_designer(the_lists.team)].assistants[the_lists.assistant]--;
                        break;
                    }
                }
            }
            if ((next_engineers[the_lists.team] == -1 || next_engineers[the_lists.team] == 0x20) && count_assistants(the_lists.team, 5) > 2) {
                for (the_lists.assistant = 4; the_lists.assistant >= 0; the_lists.assistant--) {
                    if (engineers[find_engineer(the_lists.team)].assistants[the_lists.assistant] != 0) {
                        engineers[find_engineer(the_lists.team)].assistants[the_lists.assistant]--;
                        break;
                    }
                }
            }
            if ((next_mechanics[the_lists.team] == -1 || next_mechanics[the_lists.team] == 0x20) && count_assistants(the_lists.team, 6) > 3) {
                for (the_lists.assistant = 4; the_lists.assistant >= 0; the_lists.assistant--) {
                    if (mechanics[find_mechanic(the_lists.team)].assistants[the_lists.assistant] != 0) {
                        mechanics[find_mechanic(the_lists.team)].assistants[the_lists.assistant]--;
                    }
                }
            }
            if ((the_new_managers[the_lists.team] == -1 || the_new_managers[the_lists.team] == 0x20) && count_assistants(the_lists.team, 7) > 1) {
                for (the_lists.assistant = 4; the_lists.assistant >= 0; the_lists.assistant--) {
                    if (commercial_managers[find_commercial_manager(the_lists.team)].assistants[the_lists.assistant] != 0) {
                        commercial_managers[find_commercial_manager(the_lists.team)].assistants[the_lists.assistant]--;
                        break;
                    }
                }
            }
        }
    }
    for (the_lists.assistant = 0; the_lists.assistant < 0x20; the_lists.assistant++) {
        the_lists.team = commercial_managers[the_lists.assistant].team;
        if (the_lists.team < 0xe && teams[the_lists.team].control != 1 && commercial_managers[the_lists.assistant].commission > 5) {
            commercial_managers[the_lists.assistant].commission = 1;
        }
    }
}
