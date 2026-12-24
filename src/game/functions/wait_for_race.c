/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00530970.

#include "text.h"

extern char text_buffer[];
extern int app_instance;
void send_own_team();
void open_notice();
void load_race_pictures();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void wait_for_race()
{

    open_notice(load_text(0x3b21), 1, 0);
    send_own_team();
    load_race_pictures();
}
