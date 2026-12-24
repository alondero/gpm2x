/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ce040.

#include "sponsor.h"
#include "track.h"
#include "team.h"

unsigned int sponsor_is_available(int team, unsigned int sponsor);
int sponsor_offer(int team, int sponsor, int zone);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);

void offer_home_sponsors(void)
{
    int amount;
    int h;
    int other_team;
    int i;

    for (other_team = 0; other_team < 0xd; other_team = other_team + 1) {
        if (teams[other_team].control == 1) {
            for (h = 0; h < 0x1a; h = h + 1) {
                if (sponsors[h].country == current_track.country) {
                    if (sponsor_is_available(other_team, h, 1) == 1) {
                        for (i = 0; i < 0x16; i = i + 1) {
                            if (teams[other_team].sponsor[i] == 0xff) {
                                amount = sponsor_offer(other_team, h, i) / 0x14;
                                amount = amount * 1000;
                                amount = amount / 1000;
                                if (1000 < amount) {
                                    send_mail(other_team, 0, 4, 0, h, i, amount, 1, 0xffffffff);
                                    i = 0x1e;
                                    h = 0x1a;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
