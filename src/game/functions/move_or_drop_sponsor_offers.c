/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d77a0.

#include "mail.h"
#include "team.h"

extern short mail_count[];
extern short player_team;
int remove_deleted_mail(int team);

void move_or_drop_sponsor_offers(void)
{
    int the_message;
    int i;

    for (the_message = 0; mail_count[player_team] > the_message; the_message = the_message + 1) {
        if (((mail[player_team][the_message].kind == 4) &&
            (mail[player_team][the_message].values[0] == 0)) &&
            (teams[player_team].sponsor[mail[player_team][the_message].values[2]] !=
            0xff)) {
            for (i = 0; i < 0x16; i = i + 1) {
                if (teams[player_team].sponsor[i] == 0xff) {
                    mail[player_team][the_message].values[2] = i;
                    return;
                }
            }
            mail[player_team][the_message].kind = 0xffff;
        }
    }
    remove_deleted_mail((int)player_team);
}
