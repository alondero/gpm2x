/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e8470.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern short page_context;
extern int page_choice_1;
extern char text_buffer[];
extern int control_pictures;
extern short player_team;
extern char title_buffer[];
extern int page_button_pictures;
extern int main_window;
extern int app_instance;
extern short current_year;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_achievement_page(void);
int open_race_results(void);
int show_drivers_championship_page(void);
int show_constructors_championship_page(void);
int show_drivers_points_page(void);
int show_past_winners_page(void);

void open_results_page(unsigned int icon)
{

    control_pictures = page_button_pictures;
    load_file("general.edy", control_pictures, 0x7bc0);
    page_choice_1 = (int)(short)player_team;
    switch(icon) {
    case 0:
        show_drivers_championship_page();
        break;
    case 1:
        show_constructors_championship_page();
        break;
    case 2:
        show_drivers_points_page();
        break;
    case 3:
        if ((int)(short)current_year == 0x7cc) {
            show_message(main_window, load_text(0x1b92), load_title(0x9c5), 0x30);
        }
        else {
            page_context = 0xffff;
            show_achievement_page();
        }
        break;
    case 4:
        open_race_results();
        break;
    case 5:
        show_past_winners_page();
        break;
    }
}
