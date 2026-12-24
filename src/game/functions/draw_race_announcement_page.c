/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a42c0.

#include "network_state.h"
#include "text.h"
#include "rules.h"
#include "track.h"

extern char last_grand_prix[];
extern char advice_number;
extern char flag_picture[];
extern int page_choice_1;
extern int page_choice_2;
extern short race_index;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int country_names[];
extern int load_file_block(int, int, int, short);
extern int draw_text();
extern int draw_panel_text();
extern int draw_picture();
extern int draw_page_background();
extern int draw_two_colour_text();
extern int draw_race_phases();
extern int draw_text_file();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
extern int strncmp();

void draw_race_announcement_page(void)
{
    int c;
    int r;
    int b;
    int x_2;
    char text_9[100];

    c = 0;
    load_file_block("flagpics.edy", (int)flag_picture, 0x800, current_track.country);
    draw_page_background(0x31);
    draw_picture(0, 0x140, 0x41, 0x40, 0x20, (int)flag_picture);
    text_colour = 0xb;
    if (page_choice_1 == 0) {
        draw_text(load_text(0x1c0f), 0x24, 0x3f, 4);
    }
    else {
        if (page_choice_1 == 1) {
            text_colour = 0xdc;
            draw_text(load_text(0x1c10), 0x24, 0x3f, 4);
            draw_text(load_text(0x1c11), 0x24, 0xcb, 6);
            sprintf((int)text_9, "cirkit%d.txt", rules.season_tracks[race_index]);
            advice_number = 0;
            draw_text_file((int)text_9, 0x24, 0xe3, 0, 0xdc);
        }
        else {
            if (page_choice_1 == 2) {
                text_colour = 0xdc;
                draw_text(load_text(0x23aa), 0x24, 0x3f, 6);
                draw_text(load_text(0x1c11), 0x24, 0xcb, 6);
                sprintf((int)text_9, "cirkit%d.txt", page_choice_2);
                advice_number = 0;
                draw_text_file((int)text_9, 0x24, 0xe3, 0, 0xdc);
            }
        }
    }
    text_colour = 0xb;
    r = 0x56;
    draw_two_colour_text(load_text(0x1c12), (int)current_track.name, 0xdc, 0xb, 0x24, r, 0);
    strcpy((int)last_grand_prix, (int)current_track.name);
    r += 0x12;
    draw_two_colour_text(load_text(0x1c13), country_names[current_track.country], 0xdc, 0xb, 0x24, r, 0);
    r += 0x12;
    if (strncmp((int)(current_track.qualifying_record_driver), load_text(0x384), 0xa) != 0 && current_track.qualifying_record_minutes != 0x270f) {
        sprintf((int)text_9, "%.2d:%.2d:%.3d", current_track.qualifying_record_minutes, current_track.qualifying_record_seconds, current_track.qualifying_record_fraction);
    }
    else {
        sprintf((int)text_9, "----");
    }
    b = draw_two_colour_text(load_text(0x3b00), (int)text_9, 0xdc, 0xb, 0x24, r, 0) + 2;
    text_colour = 0xdc;
    x_2 = draw_text(load_text(0x1c16), b, r, 0);
    text_colour = 0xb;
    if (strncmp((int)(current_track.qualifying_record_driver), load_text(0x384), 0xa) != 0) {
        draw_text((int)(current_track.qualifying_record_driver), x_2, r, 0);
    }
    else {
        draw_text("----", x_2, r, 0);
    }
    r += 0x12;
    if (strncmp((int)(current_track.lap_record_driver), load_text(0x384), 0xa) != 0 && current_track.qualifying_record_minutes != 0x270f) {
        sprintf((int)text_9, "%.2d:%.2d:%.3d", current_track.lap_record_minutes, current_track.lap_record_seconds, current_track.lap_record_fraction);
    }
    else {
        sprintf((int)text_9, "----");
    }
    b = draw_two_colour_text(load_text(0x1c15), (int)text_9, 0xdc, 0xb, 0x24, r, 0);
    text_colour = 0xdc;
    x_2 = draw_text(load_text(0x1c16), b, r, 0);
    text_colour = 0xb;
    if (strncmp((int)(current_track.lap_record_driver), load_text(0x384), 0xa) != 0) {
        draw_text((int)(current_track.lap_record_driver), x_2, r, 0);
    }
    else {
        draw_text("----", x_2, r, 0);
    }
    r += 0x12;
    draw_two_colour_text(load_text(0x1c17), (int)(current_track.last_winner), 0xdc, 0xb, 0x24, r, 0);
    r += 0x12;
    draw_two_colour_text(load_text(0x1c18), (int)(current_track.last_winning_team), 0xdc, 0xb, 0x24, r, 0);
    if (network.mode != 0 && network.player != 0 && page_choice_1 == 0) {
        draw_race_phases(0);
    }
    else {
        if (page_choice_1 == 0) {
            draw_text(load_text(0x1c19), 0x24, 0xcb, 6);
            for (; c < 5; c++) {
                draw_panel_text(load_text(c + 0x262), ((c < 3) - 1 & 0xaf) + 0x23, (c >= 3 ? (c - 3) * 0x30 + 0xdc : c * 0x30 + 0xdc) + 8, 0, 0xdc);
            }
        }
    }
}
