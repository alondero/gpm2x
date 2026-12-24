/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475820.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char text_colour;
extern unsigned char title_buffer[];
extern int main_window;
extern int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_car_design_page(void);
int load_research_pictures(void);
int show_acquire_technology_page(void);
int open_research_projects_page(void);

void open_research_page(int icon)
{

    text_colour = 0xb;
    load_research_pictures();
    switch (icon) {
    case 0:
        open_research_projects_page();
        break;
    case 1:
        show_car_design_page();
        break;
    case 2:
        if (teams[player_team].technology_enquiries > 0) {
            show_message(main_window, load_text(0x1edd), load_title(0x1ede), 0);
        }
        else {
            show_acquire_technology_page();
        }
        break;
    }
}
