/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046e4c0.

#include "text.h"
#include "part.h"
#include "team.h"

extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int close_panel();
extern int show_message();
extern int fit_part();
extern int take_spare_parts();
extern int send_fitted_parts();
extern int can_refit_car();
extern int lowest_rated_part();
extern int part_can_be_chosen();
extern int reload_part_pictures();
extern int money_text();
extern int newest_part();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void fit_lowest_rated_parts(int team, int seat, int first_component, int end_component)
{
    char this_text[200];
    int score_8;
    int amount_4;
    int the_work;
    int the_part;
    int new_parts[19];
    int part_owned_2;
    int this_component;
    int i;

    amount_4 = 0;
    the_work = 0;
    for (this_component = first_component; end_component > this_component; this_component++) {
        if (part_can_be_chosen(team, seat, this_component) != 0) {
            score_8 = 0x7fff;
            the_part = newest_part(team, this_component);
            for (i = 0; the_part >= i; i++) {
                if (parts[(this_component << 4) + i].score <= score_8) {
                    part_owned_2 = teams[team].part_owned[this_component][i];
                    score_8 = parts[(this_component << 4) + part_owned_2].score;
                    new_parts[this_component] = part_owned_2;
                }
            }
            amount_4 += parts[new_parts[this_component] + (this_component << 4)].cost;
            the_work += 0xa;
        }
    }
    if (can_refit_car(team, the_work, amount_4) != 0) {
        sprintf((int)this_text, load_text(0x2718), money_text(amount_4));
        if (show_message(main_window, (int)this_text, load_title(0x26fa), 1) == 1) {
            for (this_component = first_component; end_component > this_component; this_component++) {
                if (part_can_be_chosen(team, seat, this_component) != 0 && fit_part(team, seat, this_component, new_parts[this_component], 0) == 0 && take_spare_parts(team, teams[team].part_owned[this_component][i]) != 0) {
                    fit_part(team, seat, this_component, ((unsigned char (*)[16])(&teams[team].part_owned[0][lowest_rated_part(team, this_component)]))[this_component][0], 0);
                }
            }
            send_fitted_parts(team, seat);
            close_panel(4);
            reload_part_pictures();
        }
    }
}
