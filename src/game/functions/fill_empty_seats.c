/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cc8c0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "network_state.h"
#include "text.h"
#include "rules.h"
#include "driver.h"
#include "team.h"
#include "message_type.h"

extern unsigned char text_buffer[];
extern unsigned char DAT_0069cf0c;
extern short race_index;
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned char * driver_name(int driver);
int swap_driver_records(int driver, int other_driver);
unsigned char * next_contract(int team, int role);
unsigned int driver_has_next_contract(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int rand();
int sprintf();

void fill_empty_seats(int team, int other_team)
{
    int the_team;
    struct {
        int count_7;
        int the_values[6];
    } packet_a;
    struct driver *driver_2;
    short *the_contract_ptr;
    int session_n;
    int durability_2;
    int *out_2;
    char text_9[200];
    int driver_index_5;

    for (the_team = team; the_team <= other_team; the_team = the_team + 1) {
        packet_a.count_7 = 0;
        out_2 = packet_a.the_values;
        if (teams[the_team].control != 2) {
            for (session_n = 0; session_n < 3; session_n = session_n + 1) {
                if ((find_driver(the_team, session_n) == 0) &&
                    ((teams[the_team].control == 0 || (session_n < 2)))) {
                    driver_index_5 = 0;
                    while (((drivers[driver_index_5].retired != 0 ||
                        (drivers[driver_index_5].team != 14)) && (driver_index_5 < 0x4e))) {
                        driver_index_5 = driver_index_5 + 1;
                    }
                    if (driver_index_5 >= 0x4e) {
                        driver_index_5 = (int)(char)swap_driver_records(0xffffffff, driver_index_5);
                    }
                    else {
                        driver_2 = &drivers[driver_index_5];
                    }
                    durability_2 = ((rand() * 2) / 0x7fff) * 0x10 + ((unsigned int)rules.races_in_season - (int)race_index);
                    if (teams[the_team].control == 1) {
                        durability_2 = 1;
                    }
                    else {
                        if (driver_has_next_contract(driver_index_5) != 0) {
                            the_contract_ptr = (short *)next_contract(the_team, session_n);
                            if (the_contract_ptr[25] > 0) {
                                durability_2 = (int)the_contract_ptr[25];
                            }
                            else {
                                durability_2 = 1;
                            }
                        }
                    }
                    driver_2->team = (unsigned char)the_team;
                    driver_2->seat = (unsigned char)session_n;
                    driver_2->contract_races_left = (unsigned char)durability_2;
                    driver_2->contract_races = driver_2->contract_races_left;
                    if (teams[the_team].control == 1) {
                        sprintf(text_9, load_text(0x23a0), load_title(session_n + 0x134), driver_name(driver_index_5));
                        if (network.mode != 0) goto message_done;
                    message_body:
                        show_message_box(main_window, text_9, load_text(0x2201), 0);
                    message_done:
                        ;
                        *out_2 = session_n;
                        out_2 = out_2 + 1;
                        *out_2 = driver_index_5;
                        out_2 = out_2 + 1;
                        packet_a.count_7 = packet_a.count_7 + 1;
                    }
                }
            }
            if ((network.mode != 0) && (network.player == 0)) {
                if ((the_team >= 0) && (network.players > the_team)) {
                    send_packet(MSG_STAND_IN_DRIVERS, 0, the_team, 0, &packet_a.count_7, 0x1c);
                }
            }
        outer_bottom:
            ;
        }
    }
}
