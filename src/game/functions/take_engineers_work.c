/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c1cc0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "staff.h"
#include "team.h"

extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern int app_instance;
int find_engineer(int team);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);

unsigned int take_engineers_work(int team, int amount)
{

    if (amount < teams[team].engineering.available) {
        teams[team].engineering.available = teams[team].engineering.available - amount;
    }
    else {
        show_message(main_window, load_text(0x1b02), load_title(0x1b03), 0);
        teams[team].engineers_refusals++;

        if (teams[team].engineers_refusals == 25) {
            if (0 < engineers[find_engineer(team)].morale) {
                engineers[find_engineer(team)].morale--;
            }
        }
        return 0;
    }
    return 1;
}
