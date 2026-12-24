/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00442b50.

#include "text.h"
#include "rules.h"
#include "track.h"

extern short page_context;
extern unsigned char chosen_circuit;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int testing_costs[][21];
extern int country_names[];
extern int cost_of_testing();
extern int draw_shaded_text();
extern int show_area();
extern int draw_shaded_money();
extern int prefixed_money_text();
extern int prefixed_money_text_2();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
extern int strncmp();

void draw_circuit_details(int redraw)
{
    char text[132];
    int the_track;
    int unread_a;
    int j;
    int amount_5;
    int unread_2;
    int amount_6;
    int k;

    the_track = chosen_circuit;
    unread_a = the_track % 5 * 0x51 + 0x21;
    unread_2 = (the_track / 5 & 3) * 0x64 + 0x32;
    amount_5 = 0;
    k = 0x66;
    text_colour = 0xb;
    k += 0x20;
    draw_shaded_text((int)(tracks[the_track].name), 0x1f4, k, 0x6a, 0x700);
    k += 0x20;
    draw_shaded_text(country_names[tracks[the_track].country], 0x1f4, k, 0x6a, 0x700);
    k += 0x20;
    draw_shaded_text((int)(tracks[the_track].last_winner), 0x1f4, k, 0x6a, 0x700);
    if (strncmp((int)(tracks[the_track].qualifying_record_driver), load_text(0x384), 0xa) != 0) {
        sprintf((int)text, "%.2d:%.2d:%.3d", tracks[the_track].qualifying_record_minutes, tracks[the_track].qualifying_record_seconds, tracks[the_track].qualifying_record_fraction);
    }
    else {
        strcpy((int)text, "----");
    }
    k += 0x20;
    draw_shaded_text((int)text, 0x1f4, k, 0x6a, 0x700);
    if (strncmp((int)(tracks[the_track].lap_record_driver), load_text(0x384), 0xa) != 0) {
        k += 0x10;
        draw_shaded_text((int)(tracks[the_track].qualifying_record_driver), 0x1f4, k, 0x6a, 0x700);
    }
    else {
        k += 0x10;
        draw_shaded_text("----", 0x1f4, k, 0x6a, 0x700);
    }
    if (strncmp((int)(tracks[the_track].lap_record_driver), load_text(0x384), 0xa) != 0) {
        sprintf((int)text, "%.2d:%.2d:%.3d", tracks[the_track].lap_record_minutes, tracks[the_track].lap_record_seconds, tracks[the_track].lap_record_fraction);
    }
    else {
        strcpy((int)text, "----");
    }
    k += 0x20;
    draw_shaded_text((int)text, 0x1f4, k, 0x6a, 0x700);
    if (strncmp((int)(tracks[the_track].lap_record_driver), load_text(0x384), 0xa) != 0) {
        k += 0x10;
        draw_shaded_text((int)(tracks[the_track].lap_record_driver), 0x1f4, k, 0x6a, 0x700);
    }
    else {
        k += 0x10;
        draw_shaded_text("----", 0x1f4, k, 0x6a, 0x700);
    }
    if (page_context == 0) {
        for (j = 0; j < 0x10; j++) {
            amount_5 = (int)((unsigned int)(testing_costs[tracks[the_track].country][rules.season_tracks[j]]) + amount_5);
        }
        k += 0x30;
        draw_shaded_money("", amount_5, 0x1f4, k, 0x6a, 0x700);
    }
    else {
        amount_6 = cost_of_testing(player_team, chosen_circuit);
        sprintf((int)text, load_text(0x129a), prefixed_money_text("", amount_6), prefixed_money_text_2("", 0x7d0));
        k += 0x20;
        draw_shaded_money("", amount_6, 0x1f4, k, 0x6a, 0x700);
    }
    if (redraw != 0) {
        show_area(0x1d6, 0x37, 0x96, 0x172);
    }
}
