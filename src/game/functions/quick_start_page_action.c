/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004463c0.

#include "team.h"

extern unsigned char page_text;
extern int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char team_names;
extern int active_control;
extern unsigned char * manager_names[];
int close_panel(int flags);
int show_main_page(void);
int name_every_chassis(void);
int show_career_options_page(void);
int set_up_new_game(void);
int show_team_logo_panel(void);
int show_select_team_panel(void);
int start_movie_test();
int play_next_test_movie(void);
int next_page_text_field(int first, int last);
unsigned int play_movie(char *name, unsigned int script, int rate, unsigned int x, unsigned int y, unsigned int flags, unsigned int callback);
int _stricmp();
int strcpy();

void quick_start_page_action(void)
{
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, (char *)&page_text + 0x96);
    strcpy(manager_names[teams[0].manager], (char *)&page_text + 0xc8);
    switch(active_control) {
    case 0:
        break;
    case -1:
        next_page_text_field(3, 4);
        break;
    case 1:
        close_panel(4);
        set_up_new_game();
        name_every_chassis();
        show_main_page();
        break;
    case 2:
        close_panel(4);
        show_career_options_page();
        break;
    case 5:
        if (_stricmp(&team_names, "flitest") == 0) {
            start_movie_test();
        }
        else {
            page_choice_1 = 0;
            page_choice_2 = 2;
            close_panel(4);
            show_team_logo_panel();
        }
        break;
    case 6:
        if (_stricmp(&team_names, "flitest") == 0) {
            play_movie(manager_names[0], "NULL", 10, 0x9b, 0x7e, 0, (void *)play_next_test_movie);
        }
        else {
            close_panel(4);
            show_select_team_panel();
        }
        break;
    }
}
