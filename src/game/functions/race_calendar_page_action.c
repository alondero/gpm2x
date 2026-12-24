/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00443cb0.

#include "rules.h"
#include "control.h"
#include "track.h"

extern unsigned char chosen_circuit;
extern char chosen_country;
extern int edited_calendar[];
extern int calendar_race;
extern char ui_mode;
extern char page_background;
extern int panel_control;
extern int active_control;
extern int show_customise_game_panel();
extern int draw_chosen_circuit();
extern int draw_calendar_row();
extern int show_area();
extern int restore_area();

void race_calendar_page_action(void)
{
    int row_j;
    int i;
    int x_j;
    int y_k;

    i = chosen_circuit;
    x_j = i % 5 * 0x51 + 0x21;
    y_k = (i / 5 & 3) * 0x64 + 0x32;
    switch (active_control) {
        return;
    case 2:
        for (i = 0; i < 0x10; i++) {
            rules.season_tracks[i] = edited_calendar[i];
        }
    case 1:
        current_track = tracks[rules.season_tracks[0]];
        page_background = 0xff;
        show_customise_game_panel();
        return;
    default:
        if (chosen_value() == 1) {
            row_j = calendar_race;
            calendar_race = active_control - 0x17;
            if (calendar_race != row_j) {
                draw_calendar_row(row_j, 1);
                draw_calendar_row(calendar_race, 1);
                restore_area(x_j - 4, y_k - 4, 0x48, 0x48);
                show_area(x_j - 4, y_k - 4, 0x48, 0x48);
                chosen_circuit = rules.season_tracks[calendar_race];
                chosen_country = tracks[chosen_circuit].country;
                draw_chosen_circuit(1);
            }
        }
        else {
            restore_area(x_j - 4, y_k - 4, 0x48, 0x48);
            chosen_circuit = active_control - 3;
            chosen_country = tracks[chosen_circuit].country;
            rules.season_tracks[calendar_race] = chosen_circuit;
            draw_chosen_circuit(1);
            draw_calendar_row(calendar_race, 1);
            show_area(x_j - 4, y_k - 4, 0x48, 0x48);
        }
        return;
    case 0:
        ;
    }
}
