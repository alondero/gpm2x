/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00464920.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int page_choice_1;
extern int page_choice_3;
extern int asking_price;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
int close_panel(unsigned char flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_acquire_part_panel(void);
int stop_making_part(int team, int component);
unsigned int copy_better_parts(int team, int other_team, int component);
int send_acquired_part(int team, int other_team, int component, unsigned char is_bought);
int open_acquire_technology_page(void);
int send_news(unsigned int story, unsigned int subject, unsigned int other_subject);

void swap_technology_panel_action(void)
{

    if (panel_control == 1) {
        close_panel(0);
        copy_better_parts(page_choice_1, (int)player_team, page_choice_3);
        copy_better_parts((int)player_team, page_choice_1, asking_price);
        send_acquired_part(page_choice_1, (int)player_team, page_choice_3, 1);
        send_acquired_part((int)player_team, page_choice_1, asking_price, 0);
        send_news(0x25, page_choice_1, (int)player_team);
        show_message(main_window, load_text(0x960), load_title(0x1ef0), 0);
        close_panel(4);
        stop_making_part((int)player_team, page_choice_3);
        open_acquire_technology_page();
    }
    else if (panel_control == 0) {
        close_panel(4);
        show_acquire_part_panel();
    }
}
