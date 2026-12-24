/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047b800.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "text.h"
#include "staff.h"

extern unsigned char offer_races[];
extern unsigned char chosen_offer;
extern unsigned char offer_sponsors[];
extern unsigned int offer_amounts[];
extern int page_choice_3;
extern char unsaved_changes;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
extern unsigned int sponsor_zone_x[];
extern unsigned int sponsor_zone_y[];
extern unsigned int sponsor_zone_width[];
extern unsigned int sponsor_zone_height[];
void close_panel(int flags);
void refresh_panel();
int find_commercial_manager(int team);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int find_control(int value);
void disable_control(int control);
void redraw_chosen_zone();
void sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races);
void draw_sponsor_offers_panel(void);
void restore_area(int x, int y, int width, int height);
char *money_text(int amount);
int rand();
int sprintf();

void sponsor_offers_panel_action(void)
{
    char question[300];

    switch (panel_control) {
    case 0:
        sprintf(question, load_text(0x1f73),
            money_text(offer_amounts[(unsigned int)chosen_offer]),
            offer_races[chosen_offer]);
        if (show_message(main_window, question, load_text(0x1ef1), 4) == 6) {
            close_panel(0);
            disable_control(find_control(page_choice_3 + 0x14));
            sign_sponsor(offer_sponsors[chosen_offer], (int)player_team, page_choice_3,
                offer_amounts[(unsigned int)chosen_offer],
                offer_races[chosen_offer]);
            unsaved_changes = 1;
            restore_area(sponsor_zone_x[page_choice_3],
                sponsor_zone_y[page_choice_3],
                sponsor_zone_width[page_choice_3],
                sponsor_zone_height[page_choice_3]);
            redraw_chosen_zone();
        }
        else {
            if (((rand() * 2) / 0x7fff == 0) &&
                (0 < commercial_managers[find_commercial_manager((int)player_team)].morale)) {
                commercial_managers[find_commercial_manager((int)player_team)].morale--;
            }
            show_message(main_window, load_text(0x1ef4), load_title(0x1ef1), 0);
        }
        break;
    case 1:
        close_panel(0);
        break;
    default:
        if ((&chosen_offer + 9)[panel_control] != 0xff) {
            chosen_offer = panel_control - 2;
            draw_sponsor_offers_panel();
            refresh_panel();
        }
        break;
    }
}
