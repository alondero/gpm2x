/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cba90.

#include "network_state.h"
#include "team.h"

extern unsigned char team_names;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int strcat();
int strcpy();

void show_message_to_team(int team, unsigned int handle, unsigned int text, char *text_2, unsigned int flags
    )
{
    char title [200];
    int this_flag;

    this_flag = 0;
    if (teams[team].control == 1) {
        strcpy(title, text_2);
        strcat(title, " - ");
        strcat(title, &team_names + (unsigned int)teams[team].name * 0x14);
        if (network.mode != 0) {
            if (network.player == team) {
                this_flag = 1;
            }
            else {
            }
        }
        else {
            this_flag = 1;
        }
        if (this_flag != 0) {
            show_message(handle, text, title, flags);
        }
    }
}
