/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00519760.

#include "network_state.h"

extern unsigned char session_type;
extern char session_started;
extern unsigned char page_background;
void open_race_page();
void resume_race_clock();

void return_to_race_page()
{
    if (network.mode != 0) {
        page_background = 0xff;
    }
    open_race_page();
    if (session_type == 5 && session_started == 0) {
    } else {
        resume_race_clock();
    }
}
