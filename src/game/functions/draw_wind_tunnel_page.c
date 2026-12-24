/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045d700.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_wing_angles(int page_kind, int redraw);
int draw_wind_tunnel_speeds(char redraw);

void draw_wind_tunnel_page(void)
{

    draw_page_background(0x35);
    draw_wing_angles(1, 0);
    draw_wind_tunnel_speeds(0);
    text_colour = 0xb;
    draw_text(load_text(0x3b12), 0x1e, 0x47, 4);
    draw_text(load_text(0x1a90), 0x1e, 0x62, 0);
    draw_text(load_text(0x1a91), 0x1e, 0x7e, 0);
}
