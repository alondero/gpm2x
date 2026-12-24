/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041db30.

#include "staff.h"

extern char text_colour;
extern int page_subject;
extern char staff_kind;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_offer_bar(int x, int y, int width, int height, int value, int term, int drawn);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_assistant_counts(int redraw)
{
    int colourbase_4;
    int assistant;
    int this_loop;

    for (this_loop = 0; this_loop < 5; this_loop = this_loop + 1) {
        switch ((int)(char)staff_kind) {
        case 4:
            assistant = (int)designers[page_subject].assistants[4 - this_loop];
            break;
        case 5:
            assistant = (int)engineers[page_subject].assistants[4 - this_loop];
            break;
        case 6:
            assistant = (int)mechanics[page_subject].assistants[4 - this_loop];
            break;
        case 7:
            assistant = (int)commercial_managers[page_subject].assistants[4 - this_loop];
            break;
        }
        colourbase_4 = (4 - this_loop) * 6;
        draw_offer_bar(0x82, this_loop * 0x14 + 0x112, 0x2d, 0xd, assistant, colourbase_4 + 3, 0);
        text_colour = 0xb;
        draw_number(assistant, 0x96, this_loop * 0x14 + 0x112, 0);
    }
    if ((redraw & 2) != 0) {
        refresh_area(0x82, 0x112, 0xaf, 0x188);
    }
}
