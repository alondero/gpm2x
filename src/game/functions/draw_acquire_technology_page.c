/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00476ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int frame_controls(int first, int last, unsigned int flags);
int draw_technology_teams(void);

void draw_acquire_technology_page(void)
{
    int cccc;

    draw_page_background(0x27);
    frame_controls(3, page_controls[1].value + 2, 1);
    text_colour = 100;
    draw_technology_teams();
    text_colour = 0xb;
    cccc = draw_text(load_text(0x17ed), 0x25, 0x41, 4) + 10;
    draw_text(load_text(0x1806), cccc, 0x41, 6);
    text_colour = 0xdc;
    draw_text(load_text(0x1807), 0x32, 0x5a, 0);
    draw_text(load_text(0x1808), 0xa0, 0x5a, 0);
    draw_text(load_text(0x1809), 0x125, 0x5a, 0);
    draw_text(load_text(0x180a), 0x32, 0x172, 0);
}
