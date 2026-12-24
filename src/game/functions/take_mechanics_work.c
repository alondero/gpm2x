/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c17b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "staff.h"
#include "team.h"

extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern int app_instance;
int find_mechanic(int team);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int mechanics_have_work(int team, int work);

unsigned int take_mechanics_work(int team, int work)
{

    if (mechanics_have_work(team, work) == 0) {
        show_message(main_window, load_text(0x1afe), load_title(0x1aff), 0);
        teams[team].mechanics_refusals++;

        if (teams[team].mechanics_refusals == 25) {
            if (0 < mechanics[find_mechanic(team)].morale) {
                mechanics[find_mechanic(team)].morale--;
            }
        }
        return 0;
    }
    else {
        teams[team].mechanics.available = teams[team].mechanics.available - work;
    }
    return 1;
}
