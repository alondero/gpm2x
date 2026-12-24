/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ab0e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "network_state.h"
#include "text.h"
#include "result.h"
#include "car.h"
#include "team.h"

extern short race_screen;
extern char race_page_open;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern short lap_record_broken;
unsigned char * driver_name(int driver);
int enable_control(int control, int redraw);
int send_qualifying_times(void);
HCURSOR set_cursor(LPCSTR cursor_id);
int add_system_menu(void);
unsigned int car_passes_check(int car, UINT string_id);
int show_network_message(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags);
int sprintf();

void finish_qualifying(void)
{
    char this_text[200];
    int the_index;

    enable_control(1, 1);
    set_cursor(0x7f00);
    race_screen = 5;
    if (network.mode == 0) {
        add_system_menu();
    }
    send_qualifying_times();
    if (lap_record_broken != 0) {
        sprintf(this_text, load_text(0x3b10), driver_name((int)qualifying_times.rows[0].driver),
            (int)qualifying_times.rows[0].minutes, (int)qualifying_times.rows[0].seconds, (int)qualifying_times.rows[0].fraction);
        race_page_open = 0;
        if (!((network.mode == 0) || ((network.mode != 99) && (network.mode != 1)))) {
        }
        else {
            show_network_message(main_window, this_text, load_title(0x2404), 0);
        }
    }
    for (the_index = 0; the_index < 0x27; the_index = the_index + 1) {
        if ((cars[the_index].status < STATUS_NOT_RUNNING) &&
            (teams[cars[the_index].team].control == 1)) {
            car_passes_check(the_index, 0x3b9a);
        }
    }
}
