/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047b0f0.

#include "sponsor.h"
#include "team.h"
#include "message_type.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int memcpy();

void sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races)
{
    unsigned char data [28];

    teams[team].sponsor[slot] = (unsigned char)sponsor;
    teams[team].sponsor_value[slot] = amount;
    teams[team].sponsor_races_left[slot] = (unsigned char)races;
    teams[team].sponsor_races[slot] = (unsigned char)races;
    teams[team].sponsor_is_one_off[slot] = 0;
    teams[team].sponsor_count++;

    teams[team].sponsor_income = teams[team].sponsor_income + amount;
    sponsors[sponsor].team = (short)team;
    sponsors[sponsor].money_signed = sponsors[sponsor].money_signed + amount;
    sponsors[sponsor].money_left = sponsors[sponsor].money_left - amount;
    data[0] = (unsigned char)sponsor;
    memcpy(data + 2, &sponsors[sponsor], 0x1a);
    send_packet(MSG_SPONSOR, 0, TO_OTHERS, 0, data, 0x1c);
    send_mail(team, 0, 3, sponsor, slot, amount, races);
}
