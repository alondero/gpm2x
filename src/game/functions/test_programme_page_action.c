/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00518fc0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "testing.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char test_is_under_way;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char small_pictures;
extern int active_control;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_main_page(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int restore_area(int x, int y, int width, int height);
int return_from_testing(void);

void test_programme_page_action(void)
{
    int bit;
    int picture;

    picture = -1;
    switch (active_control) {
    case 0:
        break;
    case 1:
        test_results[player_team].programme = (unsigned char)page_choice_1;
        teams[player_team].races_since_test = 0;
        teams[player_team].tests_today++;
        test_is_under_way = 1;
        return_from_testing();
        break;
    case 2:
        show_main_page();
        break;
    default:
        bit = active_control - 3;
        if (((page_choice_1 & 1 << bit) == 0) && (page_choice_2 < 2)) {
            picture = 1;
            page_choice_2 = page_choice_2 + 1;
        }
        else if ((page_choice_1 & 1 << bit) != 0) {
            picture = 0;
            page_choice_2 = page_choice_2 - 1;
        }
        if (picture == -1) {
            show_message(main_window, load_text(0x1d9d), load_title(0x1d9c), 0);
        }
        else {
            page_choice_1 = page_choice_1 ^ 1 << bit;
            restore_area(200, bit * 0x19 + 0x96, 0x14, 0x14);
            draw_picture(picture, 200, bit * 0x19 + 0x96, 0x14, 0x14, &small_pictures);
            show_area(200, bit * 0x19 + 0x96, 0x14, 0x14);
        }
        break;
    }
}
