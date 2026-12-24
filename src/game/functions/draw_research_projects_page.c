/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00477fe0.

#include "team.h"
#include "text.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int app_instance;
extern char text_colour;
extern int short_rating_bars[];
extern char text_buffer[];
extern int page_button_pictures;
extern short player_team;
extern int draw_text();
extern int draw_picture();
extern int draw_page_background();
extern int draw_department_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_research_projects_page(void)
{
    int this_finished_work;
    int c;
    int line_progress_n;
    int total_work_2;
    int share_done;
    int d;
    int f;
    int p;
    int e;

    d = 0x6b;
    draw_page_background(0x62);
    text_colour = 0xb;
    c = draw_text(load_text(0x17ed), 0x28, 0x32, 4) + 0xa;
    draw_text(load_text(0x3afd), c, 0x32, 6);
    text_colour = 0x64;
    draw_text(load_text(0x26c6), 0xad, 0x56, 0);
    draw_text(load_text(0x26c7), 0x10e, 0x56, 0);
    text_colour = 0xdc;
    draw_text(load_text(0x26be), 0x28, 0x46, 0);
    for (f = 0; f < 9; f++) {
        line_progress_n = teams[player_team].line_progress[f] / 0xa;
        if (line_progress_n != 0) {
            if (line_progress_n > 5) {
                draw_text(short_rating_bars[4], 0xae, d, 0);
                draw_text(short_rating_bars[line_progress_n - 6], 0xae, d + 0xe, 0);
            }
            else {
                draw_text(short_rating_bars[line_progress_n - 1], 0xae, d, 0);
            }
        }
        else {
            text_colour = 0xb;
            if (((short *)(&teams[player_team].line_share[0].line[0]))[f] != 0 || ((short *)(&teams[player_team].line_share[1].line[0]))[f] != 0 || ((short *)(&teams[player_team].line_share[2].line[0]))[f] != 0) {
                draw_text(load_text(0x3b67), 0xae, d - 3, 0);
            }
            else {
                draw_text(load_text(0x26cc), 0xae, d + 2, 0);
            }
        }
        c = 0x10e;
        for (p = 0; p < 3; p++) {
            c = p * 0x67 + 0x109;
            total_work_2 = (&teams[player_team].line_needed[f].design)[p];
            this_finished_work = (&teams[player_team].line_done[f].design)[p];
            if (total_work_2 == 0) {
                share_done = 0;
            }
            else {
                share_done = (unsigned int)(this_finished_work * 0x64) / total_work_2;
            }
            share_done = *(unsigned int *)&share_done < 0x64 ? *(unsigned int *)&share_done : 0x64;
            if (p == 0) {
                text_colour = 0xb;
                if (share_done == 0) {
                    draw_text(load_text(0x26c8), c + 2, d + 2, 0);
                }
                else {
                    if ((unsigned int)share_done <= 0) {
                        draw_text(load_text(0x26c9), c + 2, d + 2, 0);
                    }
                    else {
                        share_done = (unsigned int)share_done / 0xa;
                    }
                }
            }
            else {
                share_done = (unsigned int)share_done / 0xa;
            }
            for (e = 0; share_done / 2 > e; e++) {
                draw_picture(p + 1, c, d, 0x14, 0x14, page_button_pictures);
                c += 0x14;
            }
            if ((share_done & 1) != 0) {
                draw_picture(p + 4, c, d, 0x14, 0x14, page_button_pictures);
            }
        }
        d += 0x20;
    }
    draw_department_bar(0, 0xc3, 0x1ab, 0, 0);
    draw_department_bar(2, 0x13b, 0x1ab, 0, 0);
    draw_department_bar(1, 0x1b3, 0x1ab, 0, 0);
    text_colour = 0xb;
    draw_text(load_text(0x1c53), 0xc3, 0x19b, 0);
    draw_text(load_text(0x1c55), 0x13b, 0x19b, 0);
    draw_text(load_text(0x1c54), 0x1b3, 0x19b, 0);
}
