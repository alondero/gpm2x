/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043d3a0.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#include <windows.h>
#undef strcat
#include "text.h"

extern unsigned char new_game_is_open;
extern int page_choice_1;
extern unsigned char text_buffer[];
extern unsigned int main_window;
extern int app_instance;
extern unsigned char page_background;
extern int panel_control;
extern char app_title[];
int close_panel(int flags);
int show_main_page(void);
int load_team_logo();
int name_every_chassis(void);
int set_up_new_game(void);
int show_winning_points_panel(void);
int show_customise_engine_panel(int choice);
int show_race_calendar_page(void);
int return_to_teams_panel();
int show_swap_drivers_panel(void);
unsigned int show_time_control_panel(void);
int start_time_limit(void);
int show_customise_drivers_panel(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int save_or_load(int mode, char *name);
int strcat();

void customise_game_panel_action(void)
{
    CHAR other_name[200];

    switch(panel_control) {
    case 0:
        close_panel(4);
        name_every_chassis();
        page_background = 0xff;
        load_team_logo();
        if (new_game_is_open == 1) {
            set_up_new_game();
            if (show_time_control_panel() == 1) {
                start_time_limit();
            }
            else {
                show_main_page();
            }
        }
        else {
            show_main_page();
        }
        new_game_is_open = 0;
        break;
    case 1:
        page_choice_1 = 0;
        close_panel(4);
        show_customise_drivers_panel();
        break;
    case 2:
        close_panel(4);
        show_swap_drivers_panel();
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        close_panel(4);
        save_or_load(1, "gptmp.~tm");
        show_customise_engine_panel(panel_control - 2);
        break;
    case 8:
        close_panel(4);
        show_winning_points_panel();
        break;
    case 9:
        if (save_or_load(0x10, "") == 0) {
            show_message(main_window, load_text(0x3b86), app_title, 0);
        }
        break;
    case 10:
        if (save_or_load(2, "") == 0) {
            show_message(main_window, load_text(0x2409), app_title, 0);
        }
        break;
    case 0xb:
        GetPrivateProfileStringA
            ("GPM_PATHS", "GAME", "c:\\mps\\gpm2", other_name, 200,
            "GPM2MICP.INI");
        strcat(other_name, "\\defaults.gcf");
        if (save_or_load(0x10, other_name) == 0) {
            show_message(main_window, load_text(0x3bad), app_title, 0);
        }
        break;
    case 0xc:
        close_panel(4);
        return_to_teams_panel();
        break;
    case 0xd:
        show_race_calendar_page();
        break;
    }
}
