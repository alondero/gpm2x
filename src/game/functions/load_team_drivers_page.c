/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00413200.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"

extern int control_pictures;
extern short player_team;
extern int page_subject;
extern int page_button_pictures;
extern int graphics_buffer;
extern int page_subject_is_new;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int show_team_drivers_page(void);

void load_team_drivers_page(void)
{
    if (network.mode != 0) {
        page_subject = network.player;
    }
    else {
        page_subject = (int)player_team;
    }
    page_subject_is_new = 0;
    control_pictures = page_button_pictures;
    load_file("persbutt.edy", control_pictures, 0x5280);
    load_file("flagpics.edy", graphics_buffer, 0xc004);
    show_team_drivers_page();
}
