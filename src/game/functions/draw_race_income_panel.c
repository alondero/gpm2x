/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047aad0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "sponsor.h"
#include "track.h"
#include "team.h"

extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern int app_instance;
extern unsigned char * sponsor_names[];
extern unsigned char * country_names[];
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int sprintf();

void draw_race_income_panel(void)
{
    int count_a;
    int the_scan;
    int flag_8;
    int g;
    unsigned int this_pairs[60];
    int this_displayed;
    char this_text[12];
    unsigned int group_a;

    count_a = 0;
    this_displayed = 0;
    the_scan = 0;
    group_a = 0;
    g = 0x46;
    draw_panel_text(load_text(0x1894), 0x14, 0x20, 0, 0xdc);
    draw_panel_text(country_names[current_track.country], 0x14, 0x2e, 0, 100);
    draw_panel_text(load_text(0x1895), 0x14, 0x3c, 0, 0xdc);
    for (the_scan = 0; the_scan < 0x1a; the_scan = the_scan + 1) {
        if (sponsors[the_scan].country == current_track.country) {
            g = g + 0xe;
            draw_panel_text(sponsor_names[sponsors[the_scan].id], 0x14,
                g, 0, 0xb);
            if (sponsors[the_scan].team == player_team) {
                draw_panel_text("*", 0xb9, g, 0, 0xb);
            }
        }
    }
    draw_panel_text(load_text(0x1896), 0x14, g + 0x1e, 0, 0xdc);
    draw_panel_text(load_text(0x1897), 0x14, g + 0x2c, 0, 0xdc);
    draw_line(0x131, panel_y + 0x32, 0x131, panel_y + 0xeb, 0xb);
    draw_line(0x132, panel_y + 0x32, 0x132, panel_y + 0xeb, 100);
    draw_panel_text(load_text(0x1898), 0xd7, 0x20, 0, 0xdc);
    for (the_scan = 0; the_scan < 0x1e; the_scan = the_scan + 1) {
        if (teams[player_team].sponsor[the_scan] != 0xff) {
            this_pairs[count_a * 2] = (unsigned int)teams[player_team].sponsor[the_scan];
            this_pairs[count_a * 2 + 1] = (unsigned int)teams[player_team].sponsor_races_left[the_scan];
            count_a = count_a + 1;
        }
    }
    if (count_a != 0) {
        g = 0x28;
        do {
            the_scan = 0;
            goto scan_test;
        scan_increment:
            the_scan = the_scan + 1;
        scan_test:
            if (the_scan < count_a) {
                if (this_displayed < 0xb) {
                    flag_8 = 1;
                    if (this_pairs[the_scan * 2 + 1] == group_a) {
                        g = g + 0xe;
                        draw_panel_text((sponsor_names)
                            [sponsors[this_pairs[the_scan * 2]].id], 0xd7,
                            g, 0, 0xb);
                        this_displayed = this_displayed + 1;
                        if (flag_8 == 1) {
                            sprintf(this_text, load_text(0x1899), this_pairs[the_scan * 2 + 1]);
                            draw_panel_text(this_text, 0x17c, g, 0, 0xb);
                        }
                        else {
                            flag_8 = 0;
                        }
                    }
                    goto scan_increment;
                }
            }
        } while ((int)group_a++ < 0xb || ++this_displayed < 0xb);
    }
    else {
        draw_panel_text(load_text(0x189a), 0xeb, 0x32, 0, 0xb);
    }
}
