/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ce500.

#include "network_state.h"
#include "team.h"

extern char career_was_lost;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char season_number;
extern int show_career_end_page();
extern int find_ended_team();
extern int end_careers();
extern int add_news();

void finish_career(void)
{
    int team;

    if (network.mode != 0) {
        for (team = 0; network.players > team; team++) {
            teams[team].total_points = teams[team].total_points + teams[team].points;
            teams[team].points = 0;
        }
        end_careers();
    }
    else {
        page_choice_2 = find_ended_team();
        teams[page_choice_2].total_points = teams[page_choice_2].total_points + teams[page_choice_2].points;
        teams[page_choice_2].points = 0;
        add_news(0, 0, 0);
        career_was_lost = 1;
        if (season_number == 0xa) {
            page_choice_3 = 0x19;
        }
        else {
            if (season_number == 3 && teams[0].scenario != 0) {
                page_choice_3 = 0x17;
                career_was_lost = 1;
                switch (teams[0].scenario) {
                case 1:
                    if (teams[0].wins >= 3) {
                        page_choice_3 = 0x16;
                        career_was_lost = 0;
                    }
                    break;
                case 2:
                case 4:
                    if (teams[0].championships >= 1) {
                        page_choice_3 = 0x16;
                        career_was_lost = 0;
                    }
                    break;
                case 3:
                    if (teams[0].wins >= 1) {
                        page_choice_3 = 0x16;
                        career_was_lost = 0;
                    }
                    break;
                case 5:
                    if (teams[0].championships >= 1 && teams[0].driver_championships >= 1) {
                        page_choice_3 = 0x16;
                        career_was_lost = 0;
                    }
                    break;
                }
            }
            else {
                if (teams[page_choice_2].cash <= 0) {
                    page_choice_3 = 0x18;
                    career_was_lost = 0;
                }
            }
        }
        show_career_end_page();
    }
}
