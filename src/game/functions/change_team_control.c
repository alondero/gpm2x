/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043cca0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int page_button_pictures;
extern unsigned int main_window;
extern unsigned int app_instance;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int count_human_teams(void);
int count_absent_teams(void);

void change_team_control(int y, int team)
{
    int initial_control;

    initial_control = teams[team].control;
    if (teams[0].scenario != 0) {
        show_message(main_window, load_text(0x23b2), load_title(0x1163), 0);
    }
    else {
        teams[team].control++;

        if (2 < teams[team].control) {
            teams[team].control = 0;
        }
        if (count_human_teams() == 0) {
            teams[team].control = 1;
        }
        if (teams[team].control == 1) {
            if (4 < count_human_teams()) {
                teams[team].control = 2;
            }
        }
        if (teams[team].control == 2) {
            if (count_absent_teams() >= 4) {
                teams[team].control = 0;
            }
        }
        if (teams[team].control == initial_control) {
            show_message(main_window, load_text(0x1162), load_title(0x1163), 0);
        }
        else {
            draw_picture(teams[team].control + 2, 0x23f, y, 0x10, 0x10, page_button_pictures);
            refresh_area(0x23f, y, 0x25d, y + 0x10);
        }
    }
}
