/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00429910.

#include "network_state.h"
#include "team.h"
#include "staff.h"
#include "driver.h"
#include "message_type.h"

extern char page_text;
extern int page_choice_1;
extern int page_choice_3;
extern char mechanic_names;
extern char engineer_names;
extern char designer_names;
extern char commercial_manager_names;
extern int letter_staff_kind;
extern char contract_age;
extern short player_team;
extern int page_subject;
extern char staff_kind;
int load_team_drivers_page(void);
int show_letter_page(void);
int put_driver_in_seat(int driver, unsigned int team, unsigned int seat, unsigned int salary, unsigned char races, unsigned int race_bonus, unsigned int championship_bonus);
int send_driver_teams(void);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int atoi();
int atol();
int memcpy();
int strcpy();

void sign_contract(void)
{
    int the_other_driver;
    struct {
        unsigned char driver;
        unsigned char kind;
        unsigned char record[174];
    } driver_packet;
    struct {
        unsigned char team;
        unsigned char place;
        unsigned char contract[52];
        unsigned char unread_bytes[2];
    } contract_packet;

    if (staff_kind == 8) {
        the_other_driver = put_driver_in_seat(page_choice_1, (int)player_team, page_choice_3,
            atol(&page_text + 0x32), atoi(&page_text + 0x64),
            atol(&page_text + 0x96), atol(&page_text + 0xc8));
        if (network.mode != 0) {
            memcpy(driver_packet.record, &drivers[page_choice_1], 0xae);
            driver_packet.driver = (unsigned char)page_choice_1;
            driver_packet.kind = 0;
            send_packet(MSG_CONTRACT_AND_DRIVER, 0, TO_EVERYONE, 0, &driver_packet.driver, 0xb0);
            if (the_other_driver != -1) {
                driver_packet.driver = (unsigned char)the_other_driver;
                memcpy(driver_packet.record, &drivers[the_other_driver], 0xae);
                send_packet(MSG_CONTRACT_AND_DRIVER, 0, TO_EVERYONE, 0, &driver_packet.driver, 0xb0);
            }
            send_driver_teams();
        }
        page_choice_1 = (int)player_team;
        page_subject = page_choice_1;
        load_team_drivers_page();
    }
    else {
        teams[player_team].contracts[staff_kind - 4].salary =
            atol(&page_text + 0x64);
        teams[player_team].contracts[staff_kind - 4].races =
            (unsigned char)atoi(&page_text + 0x96);
        teams[player_team].contracts[staff_kind - 4].race_bonus =
            atol(&page_text + 0xc8);
        teams[player_team].contracts[staff_kind - 4].championship_bonus =
            atol(&page_text + 0xfa);
        teams[player_team].contracts[staff_kind - 4].person = (unsigned char)page_choice_1;
        teams[player_team].contracts[staff_kind - 4].age = contract_age;
        switch(staff_kind) {
        case 4:
            teams[player_team].contracts[staff_kind - 4].ability =
                designers[page_choice_1].ability;
            strcpy(teams[player_team].contracts[staff_kind - 4].name,
                &designer_names + page_choice_1 * 0x14);
            break;
        case 5:
            teams[player_team].contracts[staff_kind - 4].ability =
                engineers[page_choice_1].ability;
            strcpy(teams[player_team].contracts[staff_kind - 4].name,
                &engineer_names + page_choice_1 * 0x14);
            break;
        case 6:
            teams[player_team].contracts[staff_kind - 4].ability =
                mechanics[page_choice_1].ability;
            strcpy(teams[player_team].contracts[staff_kind - 4].name,
                &mechanic_names + page_choice_1 * 0x14);
            break;
        case 7:
            teams[player_team].contracts[staff_kind - 4].ability =
                commercial_managers[page_choice_1].ability;
            strcpy(teams[player_team].contracts[staff_kind - 4].name,
                &commercial_manager_names + page_choice_1 * 0x14);
            break;
        }
        if (network.mode != 0) {
            memcpy(contract_packet.contract, &teams[player_team].contracts[staff_kind - 4], 0x34);
            contract_packet.team = (unsigned char)player_team;
            contract_packet.place = staff_kind - 4;
            send_packet(MSG_CONTRACT_OFFER, 0, TO_EVERYONE, 0, &contract_packet.team, 0x36);
        }
        letter_staff_kind = (int)staff_kind;
        page_choice_1 = (int)player_team;
        show_letter_page();
    }
}
