/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00463a80.

#include "text.h"
#include "part.h"
#include "control.h"
#include "team.h"

extern char draw_driver_aids_page[];
extern char buy_technology_panel_action[];
extern char return_to_main_page_after_news[];
extern unsigned char acquire_kind;
extern int page_draw;
extern int page_choice_1;
extern int page_choice_3;
extern char team_names[];
extern int asking_price;
extern int panel_handler;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char panel_text[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char part_count[];
extern int active_control;
extern int draw_text();
extern int show_panel();
extern int close_panel();
extern int refresh_panel();
extern int show_message();
extern int enable_control();
extern int spying_is_discovered();
extern int team_will_sell_part();
extern int ask_for_technology();
extern int book_payment();
extern int technology_cost();
extern int prefixed_money_text();
extern int send_mail();
extern int send_news();
extern int show_news_flash_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void acquire_part_panel_action(void)
{
    char text_9[200];
    int amount;
    int cost_4;

    switch (panel_control) {
    case 0:
        close_panel(0);
        return;
    default:
        if (ui_mode == 0xa) {
            page_choice_3 = panel_controls[panel_control].value;
        }
        else {
            page_choice_3 = page_controls[active_control].value;
        }
        if (acquire_kind == 1) {
            show_panel(0);
            ask_for_technology();
            return;
        }
        if (team_will_sell_part(player_team, page_choice_1, page_choice_3) == 1) {
            show_panel(4);
            if (page_draw == (int)draw_driver_aids_page) {
                cost_4 = technology_cost(page_choice_1, page_choice_3 - 0x13);
            }
            else {
                cost_4 = parts[(*(unsigned char *)(part_count + page_choice_3) + (page_choice_3 << 4)) - 1].cost >> 3;
                if (page_choice_3 == 0xf) {
                    cost_4 = parts[(*(unsigned char *)(part_count + page_choice_3) + (page_choice_3 << 4)) - 2].cost >> 3;
                }
            }
            asking_price = cost_4;
            sprintf((int)text_9, load_text(0x1f38), prefixed_money_text("", asking_price));
            text_colour = 0xb;
            draw_text((int)text_9, 0xaf, 0x140, 0);
            strcpy((int)panel_text, load_text(0x12f5));
            panel_controls[0].key = 0x6e;
            enable_control(0, 1);
            enable_control(1, 1);
            panel_handler = (int)buy_technology_panel_action;
            refresh_panel();
        }
        else {
            if (spying_is_discovered(player_team) != 0) {
                close_panel(4);
                send_news(0x28, player_team, page_choice_1);
                amount = teams[player_team].offences * 0x61a8 + 0x186a0;
                send_news(0x27, player_team, (unsigned int)amount / 0x3e8);
                book_payment(player_team, 0x18, -amount);
                show_news_flash_page(0x20, amount, (int)return_to_main_page_after_news);
            }
            else {
                sprintf((int)text_9, load_text(0x1f39), (int)(team_names + teams[page_choice_1].name * 0x14));
                show_message(main_window, (int)text_9, load_title(0x1ede), 0);
                send_news(0x21, page_choice_1, 0);
                send_mail(page_choice_1, 0, 8, -1);
            }
            teams[player_team].offences++;
        }
        return;
    }
}
