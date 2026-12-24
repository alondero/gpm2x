/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004644d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "part.h"
#include "control.h"
#include "team.h"

extern int page_draw;
extern int page_choice_1;
extern int page_choice_3;
extern char team_names;
extern int asking_price;
extern int panel_handler;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char panel_text;
extern int app_instance;
extern char part_count[];
extern unsigned char * component_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int label_letter_width(unsigned char letter);
int refresh_panel(void);
int enable_control(int control, int redraw);
int draw_driver_aids_page(void);
int buy_technology_panel_action(void);
int buy_designs_panel_action(void);
int swap_technology_panel_action(void);
int part_worth_swapping(int team, int other_team, int component_to_skip);
int technology_cost(int team, int line);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();
int strcpy();

void ask_for_technology(void)
{
    int the_component;
    int cost;
    char text_2[200];

    strcpy(&panel_text, load_text(0x12f5));
    panel_controls[0].key = 0x6e;
    panel_controls[0].underline_width = label_letter_width(panel_text);
    enable_control(0, 0);
    enable_control(1, 0);
    panel_handler = buy_technology_panel_action;
    the_component = part_worth_swapping(page_choice_1, (int)player_team, page_choice_3);
    if (the_component == -1) {
        if (page_draw == draw_driver_aids_page) {
            cost = technology_cost(page_choice_1, page_choice_3 - 0x13);
        }
        else {
            cost = parts[(unsigned int)(unsigned char)part_count[page_choice_3] + page_choice_3 * 0x10 - 1].cost;
        }
        sprintf(text_2, load_text(0x1f3b),
            &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
            prefixed_money_text("", cost));
        text_colour = 0xb;
        draw_text(text_2, 0xaf, 0x140, 0);
        panel_handler = buy_designs_panel_action;
        asking_price = cost;
    }
    else {
        sprintf(text_2, load_text(0x1f3d),
            &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
            component_names[the_component]);
        text_colour = 0xb;
        draw_text(text_2, 0xaf, 0x140, 0);
        panel_handler = swap_technology_panel_action;
        asking_price = the_component;
    }
    refresh_panel();
}
