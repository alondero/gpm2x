/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual addreframe.ss 0x004e97d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern short current_year;
int draw_text();
int text_width(int text, unsigned int font);
int draw_page_background(char background);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int sprintf();
int strcpy();

void draw_constructors_championship_page(void)
{
    int this_inner;
    int this_rows;
    int rank;
    int seen_5;
    int d;
    int c;
    char this_text[100];

    rank = 0;
    this_rows = 0;
    draw_page_background(0x24);
    text_colour = 0xb;
    sprintf(this_text, load_text(0x1bbd), (int)current_year);
    draw_aligned_text(this_text, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(this_text, 0x25, 0x35, 0xe0, 0, 0);
    text_colour = 0xdc;
    draw_text(load_text(0x1bbe), 0xa8, 0x78, 0);
    draw_text(load_text(0x1b9a), 0xcf, 0x78, 0);
    draw_text(load_text(0x1197), 0x1b8, 0x78, 0);
    text_colour = 0xb;
    for (; (int)rank < 0x10; rank = rank + 1) {
        seen_5 = 0;
        for (this_inner = 0; this_inner < 0xd; this_inner = this_inner + 1) {
            if ((teams[this_inner].position == rank) &&
                ((teams[this_inner].control != 2 ||
                ((unsigned int)teams[this_inner].points != 0)))) {
                c = 0xac;
                d = this_rows * 0x10 + 0x88;
                if (seen_5 == 1) {
                    strcpy(this_text, "==.");
                }
                else {
                    seen_5 = 1;
                    sprintf(this_text, "%.2d.", rank + 1);
                }
                if (teams[this_inner].control == 1) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
                draw_text(this_text, c, d, 0);
                draw_text(&team_names + (unsigned int)teams[this_inner].name * 0x14, 0xcf, d,
                    0);
                sprintf(this_text, "%d", (unsigned int)teams[this_inner].points);
                draw_text(this_text, 0x1d1 - text_width(this_text, 0), d, 0);
                this_rows = this_rows + 1;
            }
        }
    }
}
