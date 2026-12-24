/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00479430.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "sponsor.h"
#include "team.h"

extern unsigned char zone_class_is_open[];
extern unsigned int page_choice_2;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern int app_instance;
extern unsigned int pressed_key;
extern int sponsor_zone_x[];
extern int sponsor_zone_y[];
extern int sponsor_zone_width[];
extern int sponsor_zone_height[];
extern int zone_class[];
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int open_page(int draw, int handler, int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(int flags);
int add_icon_bar();
int sponsor_zones_page_key(void);
int draw_sponsor_zones_page(void);
int sponsor_zones_page_action(void);
unsigned int sponsor_is_available(int team, unsigned int sponsor);
int show_advice_panel(int advice);

void show_sponsor_zones_page(int transfer_came)
{
    int the_money_left;
    unsigned int a;
    int top;
    int this_count;
    int the_left;
    unsigned int budget_9;

    a = 0;
    this_count = 0;
    if (transfer_came == 0) {
        show_message(main_window, load_text(0x3b15), load_title(0x18bb), 0);
    }
    else {
        zone_class_is_open[4] = 0;
        zone_class_is_open[3] = zone_class_is_open[4];
        zone_class_is_open[2] = zone_class_is_open[3];
        zone_class_is_open[1] = zone_class_is_open[2];
        zone_class_is_open[0] = zone_class_is_open[1];
        for (; (int)a < 0x1a; a = a + 1) {
            if (sponsor_is_available((int)player_team, a, 0x10) == 1) {
                the_money_left = sponsors[a].money_left;
                budget_9 = sponsors[a].budget;
                if (budget_9 <= (unsigned int)(the_money_left * 2)) {
                    zone_class_is_open[0] = 1;
                    a = 0x1a;
                }
                if (budget_9 <= (unsigned int)(the_money_left * 5)) {
                    zone_class_is_open[1] = 1;
                }
                if (budget_9 <= (unsigned int)(the_money_left * 100) / 0xf) {
                    zone_class_is_open[2] = 1;
                }
                if (budget_9 <= (unsigned int)(the_money_left * 10)) {
                    zone_class_is_open[3] = 1;
                }
                if (budget_9 <= (unsigned int)(the_money_left * 0x14)) {
                    zone_class_is_open[4] = 1;
                }
            }
        }
        page_choice_2 = 0;
        open_page((void *)draw_sponsor_zones_page, (void *)sponsor_zones_page_action, (void *)sponsor_zones_page_key);
        add_control(99, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        for (a = 0; a < 0x16; a = a + 1) {
            if ((zone_class_is_open[zone_class[a]] == 1) &&
                (teams[player_team].sponsor[a] == 0xff)) {
                the_left = (sponsor_zone_width[a] >> 1) +
                    sponsor_zone_x[a] - 10;
                top = (sponsor_zone_height[a] >> 1) +
                    sponsor_zone_y[a] - 10;
                add_control(a + 0x14, "", the_left, top, 1, 0, 0, a * 2 + 0x5d, 0x8000);
                this_count = this_count + 1;
            }
        }
        add_icon_bar();
        show_page(0);
        if (zone_class_is_open[4] == 0) {
            show_message(main_window, load_text(0x1fa9), load_title(0x1ef1), 0);
        }
        else if (this_count == 0) {
            show_message(main_window, load_text(0x2390), load_title(0x1ef1), 0);
        }
        else {
            show_message(main_window, load_text(0x1faa), load_title(0x1ef1), 0);
        }
        show_advice_panel(0x22);
        pressed_key = 0;
    }
}
