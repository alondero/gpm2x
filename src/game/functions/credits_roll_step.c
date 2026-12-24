/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eecc0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"

extern unsigned char credits_line;
extern unsigned short roll_y;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int upper_case(unsigned char *text);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int strcpy();

void credits_roll_step(void)
{

    int credits_line_8;
    int this_y;
    char text_9 [100];

    this_y = (unsigned int)roll_y;
    credits_line_8 = (unsigned int)credits_line;
    while ((this_y < 0x168) && (credits_line_8 < 0x6a)) {
        strcpy(text_9, load_text(credits_line_8 + 5000));
        upper_case(text_9);
        draw_aligned_text(text_9, 0x14, this_y, 0xdc, 0, 0);
        this_y = this_y + 0x23;
        credits_line_8 = credits_line_8 + 1;
    }
    roll_y = roll_y - 4;
    if (roll_y < 0x28) {
        roll_y = roll_y + 0x23;
        credits_line++;
        if (credits_line == 0x6a) {
            roll_y = 0x168;
            credits_line = 0;
        }
    }
    show_area(0, 0, 0x280, 0x1cc);
}
