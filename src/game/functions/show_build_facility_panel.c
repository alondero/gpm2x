/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00460c70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_width;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int draw_build_facility_panel(void);
int build_facility_panel_action(void);
int count_missing_facilities(int team);

void show_build_facility_panel(void)
{

    int y_4;
    int facility;

    facility = 0;
    y_4 = 0x32;
    if (count_missing_facilities((int)player_team) == 0) {
        show_area(0, 0, 0x280, 0x1cc);
        show_message(main_window, load_text(0x1f12), load_title(0x1cd4), 0);
    }
    else {
        page_choice_1 = -1;
        page_choice_2 = 0;
        open_panel(load_text(0x2432), 0x140, 0xe0, 0, draw_build_facility_panel, build_facility_panel_action);
        add_panel_buttons(1);
        add_panel_control(0, load_text(0x2772), 0, 0, 2, 99, 1, 0, 0x5000);
        for (; facility < 6; facility = facility + 1) {
            if (teams[player_team].facility_state[facility] == 0) {
                add_panel_hotspot(facility, 0x12, y_4, panel_width - 0x24, 0x12);
                y_4 = y_4 + 0x12;
                if (page_choice_1 == -1) {
                    page_choice_1 = facility;
                }
            }
        }
        show_panel(0);
    }
}
