/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004297a0.

#include "network_state.h"
#include "driver.h"
#include "team.h"
#include "message_type.h"

extern unsigned char page_text;
extern unsigned char offered_driver;
extern unsigned int replaced_driver;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int atoi();
int atol();
int memcpy();

void sign_next_contract(void)
{
    struct {
        struct contract *contract;
        int place;
    } signed_contract;
    int team;
    struct {
        char team_and_place[2];
        char contract[54];
    } contract_packet;

    team = (unsigned int)drivers[replaced_driver].team;
    signed_contract.place = (unsigned int)drivers[replaced_driver].seat;
    signed_contract.contract = &teams[team].contracts[signed_contract.place + 4];
    signed_contract.contract->is_signed = 1;
    signed_contract.contract->person = offered_driver;
    signed_contract.contract->races = atoi(&page_text + 100);
    signed_contract.contract->salary = atol(&page_text + 0x32);
    signed_contract.contract->race_bonus = atol(&page_text + 0x96);
    signed_contract.contract->championship_bonus = atol(&page_text + 200);
    signed_contract.contract->races_until_start = drivers[replaced_driver].contract_races_left;
    if (network.mode != 0) {
        memcpy(contract_packet.contract, signed_contract.contract, 0x34);
        contract_packet.team_and_place[0] = (char)team;
        contract_packet.team_and_place[1] = (char)(signed_contract.place + 4);
        send_packet(MSG_CONTRACT, 0, TO_OTHERS, 0, contract_packet.team_and_place, 0x36);
    }
}
