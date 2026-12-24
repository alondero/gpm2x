/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005165f0.

#include "text.h"
#include "car.h"
#include "message_type.h"

extern short race_team;
extern short focus_car;
extern short race_seat;
extern int page_choice_3;
extern char text_buffer[];
extern int app_instance;
void dim_control();
void send_packet();
void open_notice();
void stop_notice_timer();
void load_race_pictures();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void wait_to_enter_race(void)
{

    focus_car = page_choice_3;
    race_team = cars[page_choice_3].team;
    race_seat = cars[page_choice_3].seat;
    load_race_pictures();
    dim_control(1, 1);
    open_notice(load_text(0x3b21), 1, 0);
    stop_notice_timer();
    send_packet(MSG_ON_RESULTS, 0, TO_HOST, 0, &focus_car, 2);
    return;
}
