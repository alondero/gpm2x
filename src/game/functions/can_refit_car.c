/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046db80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
unsigned char * money_text(unsigned int amount);
unsigned char * money_text_2(unsigned int amount);
int sprintf();

unsigned int can_refit_car(int team, int work, unsigned int amount)
{
    char text_9[200];

    if (teams[team].mechanics.available < work) {
        show_message(main_window, load_text(0x26f9), load_title(0x26fa), 0);
    }
    else if (teams[team].cash < amount) {
        sprintf(text_9, load_text(0x26fb), money_text(amount), money_text_2(teams[team].cash));
        show_message(main_window, text_9, load_title(0x26fa), 0);
    }
    else {
        if ((amount == 0) || (work == 0)) {
            show_message(main_window, load_text(0x26fd), load_title(0x26fa), 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
