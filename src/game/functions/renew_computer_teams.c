/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bedf0.

#include "chassis.h"
#include "driver.h"
#include "team.h"

extern unsigned char season_number;
extern unsigned char part_count[];
int name_chassis(int team, int seat);
unsigned int copy_better_parts(int team, int other_team, int component);
int team_in_position(unsigned int position);
int set_line_shares(int team, int last_position);
int give_teams_parts(void);
unsigned char * newest_part(int team, int component);
int give_computer_assistants(void);
int order_computer_teams(unsigned char *teams);
int memset();
int rand();

void renew_computer_teams(void)
{
    unsigned char *this_cursor;
    int this_outer;
    unsigned char the_team;
    int component_k;
    int this_count;
    int component;
    int driver_2;
    unsigned char the_flags[16];
    int dead_3[9];
    int part_index;
    unsigned char this_input[16];
    int other_team;

    this_cursor = this_input;
    dead_3[0] = 3;
    dead_3[1] = 4;
    dead_3[2] = -1;
    dead_3[3] = -1;
    dead_3[4] = -1;
    dead_3[5] = -1;
    dead_3[6] = -1;
    dead_3[7] = -1;
    dead_3[8] = -1;
    memset(the_flags, 0, 0xd);
    this_count = order_computer_teams(this_cursor);
    for (this_outer = 0; this_outer <= this_count; this_outer = this_outer + 1) {
        the_team = *this_cursor;
        this_cursor = this_cursor + 1;
        set_line_shares(the_team, this_outer);
        chassis[the_team][0].season_built = (unsigned short)season_number;
        chassis[the_team][1].season_built = (unsigned short)season_number;
        chassis[the_team][2].season_built = (unsigned short)season_number;
        name_chassis(the_team, 0);
        name_chassis(the_team, 1);
        name_chassis(the_team, 2);
        for (driver_2 = 0; driver_2 < (int)(9 - (unsigned int)teams[the_team].quality);
            driver_2 = driver_2 + 1) {
            component_k = rand() * 0x13 / 0x7fff;
            part_index = (int)newest_part(the_team, component_k);
            if (part_index < (int)((unsigned char)part_count[component_k] - 1)) {
                part_index = part_index + 1;
                teams[the_team].part_owned[component_k][part_index] = (unsigned char)part_index;
            }
        }
        for (driver_2 = 0; driver_2 < 0x4e; driver_2 = driver_2 + 1) {
            if (((drivers[driver_2].team == the_team) &&
                (drivers[driver_2].seat < 2)) &&
                (0x27 < drivers[driver_2].age)) {
                the_flags[the_team] = ((drivers[driver_2].seat + 1)) | the_flags[the_team];
            }
        }
    }
    give_teams_parts();
    give_computer_assistants();
    driver_2 = team_in_position(0xc);
    if (teams[driver_2].control == 0) {
        other_team = rand() * 0xd / 0x7fff;
        component = rand() * 0x1c / 0x7fff;
        if (0 < ((int)teams[other_team].security_adviser + 1) * rand() / 0x7fff) {
            copy_better_parts(other_team, driver_2, component);
        }
    }
}
