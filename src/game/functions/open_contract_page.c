/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ef360.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int page_choice_1;
extern int control_pictures;
extern short player_team;
extern char text_colour;
extern int page_subject;
extern int page_button_pictures;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int show_engine_contract_page(void);
int show_spares_contract_page(void);
int show_tyre_contract_page(void);
int show_fuel_contract_page(void);
int show_security_contract_page(void);

void open_contract_page(unsigned int icon)
{
    control_pictures = page_button_pictures;
    text_colour = 0xb;
    load_file("okadvice.edy", control_pictures, 0x2940);
    page_choice_1 = (int)player_team;
    switch(icon) {
    case 0:
        page_subject = (unsigned int)teams[player_team].engine;
        show_engine_contract_page();
        break;
    case 1:
        show_tyre_contract_page();
        break;
    case 2:
        show_spares_contract_page();
        break;
    case 3:
        show_fuel_contract_page();
        break;
    case 4:
        show_security_contract_page();
        break;
    }
}
