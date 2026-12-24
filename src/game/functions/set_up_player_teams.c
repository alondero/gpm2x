/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043cad0.

#include "team.h"

extern unsigned short mail_count[];
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
int rand();

void set_up_player_teams(void)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if (teams[team].control == 1) {
            teams[team].security_adviser = 5;
            teams[team].parts_supplier = 5;
            teams[team].parts_renewal = 5;
            teams[team].tyre_supplier = 5;
            teams[team].fuel_supplier = 5;
            mail_count[team] = 0;
            if (teams[team].difficulty != 0) {
                send_mail(team, 0, 0xe, 4, (rand() * 5) / 0x7fff, -1);
                send_mail(team, 0, 0xe, 1, (rand() * 5) / 0x7fff, -1);
                send_mail(team, 0, 0xe, 0, (rand() * 5) / 0x7fff, -1);
                send_mail(team, 0, 8, 0, (rand() * 5) / 0x7fff, -1);
            }
        }
    }
}
