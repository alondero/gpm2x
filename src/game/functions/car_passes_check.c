/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052fb30.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand
#include "network_state.h"
#include "text.h"
#include "car.h"
#include "team.h"

extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int book_payment(unsigned int team, int item, int amount);
int car_is_legal(int team, int seat, unsigned int *problems);
int send_plain_race_text(unsigned int target, unsigned int handle, unsigned int first, unsigned int second, unsigned int flags);
int rand();

unsigned int car_passes_check(int car, UINT string_id)
{
    unsigned char problems [4];

    if ((car_is_legal((int)cars[car].team,
        cars[car].seat, problems) == 0 &&
        (10000 < teams[cars[car].team].cash)
        ) && ((rand() * 3) / 0x7fff == 0)) {
        if (teams[cars[car].team].control == 1) {
            if (network.mode != 0) {
                send_plain_race_text((int)cars[car].team, main_window,
                    load_text(string_id), load_title(0x2404), 0);
            }
            else {
                show_message(main_window, load_text(string_id), load_title(0x2404), 0);
            }
            book_payment((int)cars[car].team, 0x18, 10000);
        }
        return 0;
    }
    else {
        return 1;
    }
}
