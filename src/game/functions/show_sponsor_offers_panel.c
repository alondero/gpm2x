/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047b280.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "sponsor.h"
#include "control.h"
#include "team.h"

extern char offer_races[];
extern char chosen_offer;
extern unsigned char offer_sponsors[];
extern unsigned int offer_amounts[];
extern int page_choice_3;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_width;
extern int panel_control_count;
extern int interest_wanted[];
extern unsigned int sponsor_zone_x[];
extern unsigned int sponsor_zone_y[];
extern unsigned int sponsor_zone_width[];
extern unsigned int sponsor_zone_height[];
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int find_control(int value);
int disable_control(int control);
int draw_sponsor_offers_panel(void);
int sponsor_offers_panel_action(void);
unsigned int sponsor_is_available(int team, unsigned int sponsor);
unsigned int sponsor_offer(int team, int sponsor, int zone);
int restore_area(int x, int y, int width, int height);

void show_sponsor_offers_panel(void)
{
    int i = 0;
    int lowest_a;
    int this_count = 0;
    unsigned int key[16] = {
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x71, 0x77, 0x65, 0x72, 0x74, 0x79, 0x75, 0x69
    };

    for (i = 0; i < 10; i = i + 1) {
        offer_sponsors[i] = 0xff;
    }
    for (i = 0; i < 0x1a; i = i + 1) {
        if (sponsor_is_available((int)player_team, i, 1) == 1) {
            offer_amounts[this_count] =
                sponsor_offer((int)player_team, i, page_choice_3);
            if (interest_wanted[sponsors[i].wealth] == 0) {
                lowest_a = 4;
            }
            else {
                lowest_a = (int)((unsigned int)teams[player_team].sponsor_interest[i] << 4)
                    / interest_wanted[sponsors[i].wealth];
            }
            if (lowest_a < 4) {
                lowest_a = 4;
            }
            else if (0x10 < lowest_a) {
                lowest_a = 0x10;
            }
            lowest_a >>= 1;
            lowest_a <<= 1;
            lowest_a = 0x14 - lowest_a;
            offer_races[this_count] = (unsigned char)lowest_a;
            offer_amounts[this_count] = offer_amounts[this_count] * lowest_a;
            offer_amounts[this_count] = offer_amounts[this_count] >> 4;
            if (1000 < offer_amounts[this_count]) {
                offer_sponsors[this_count] = (unsigned char)i;
                this_count = this_count + 1;
                if (this_count == 10) break;
            }
        }
    }
    if (this_count == 0) {
        show_message(main_window, load_text(0x1f72), load_title(0x1ef1), 0);
        disable_control(find_control(page_choice_3));
        restore_area(sponsor_zone_x[page_choice_3],
            sponsor_zone_y[page_choice_3],
            sponsor_zone_width[page_choice_3],
            sponsor_zone_height[page_choice_3]);
        show_area(sponsor_zone_x[page_choice_3],
            sponsor_zone_y[page_choice_3],
            sponsor_zone_width[page_choice_3],
            sponsor_zone_height[page_choice_3]);
    }
    else {
        chosen_offer = 0;
        open_panel(load_text(0x18a6), 0x140, 0x180, 4, draw_sponsor_offers_panel, sponsor_offers_panel_action);
        add_panel_buttons(2);
        for (i = 0; i < 10; i = i + 1) {
            add_panel_hotspot(offer_sponsors[i], 0x12, i * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = key[i];
        }
        show_panel(0);
    }
}
