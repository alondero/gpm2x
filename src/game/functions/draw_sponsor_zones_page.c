/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004799b0.

#include "text.h"
#include "team.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int icon_bar_pictures;
extern char page_background;
extern int draw_text();
extern int draw_picture();
extern int draw_page_background();
extern int draw_menu_titles();
extern int load_backdrop();
extern int save_screen();
extern int restore_screen();
extern int fill_area();
extern int draw_car_sponsors();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_sponsor_zones_page(void)
{
    int unread_a;
    int y;
    int x;
    char this_name[32];

    unread_a = 0;
    y = 0x154;
    x = 0xfa;
    load_backdrop("spondeal.pcx", 0x34);
    draw_menu_titles();
    sprintf((int)this_name, "cars\\carovr%d.pcx", teams[player_team].livery);
    load_backdrop((int)this_name, 0x34);
    sprintf((int)this_name, "cars\\suitcl%d.pcx", teams[player_team].livery);
    load_backdrop((int)this_name, 0x74);
    draw_car_sponsors(player_team, 0, 1);
    save_screen();
    page_background = 0xf;
    goto LAB_00479a92;
    restore_screen();
LAB_00479a92:
    ;
    draw_page_background(0xf);
    text_colour = 0xb;
    draw_text(load_text(0x1874), 0xeb, 0x13a, 0);
    draw_picture(0x5f, x, y, 0x14, 0x14, icon_bar_pictures);
    fill_area(x + 4, y + 4, 0xc, 0xc, 0xe2);
    draw_picture(0x61, x, y + 0x14, 0x14, 0x14, icon_bar_pictures);
    fill_area(x + 4, y + 0x18, 0xc, 0xc, 0x64);
    draw_picture(0x83, x, y + 0x28, 0x14, 0x14, icon_bar_pictures);
    fill_area(x + 4, y + 0x2c, 0xc, 0xc, 0xea);
    text_colour = 0xb;
    draw_text(load_text(0x226c), x + 0x18, y, 0);
    draw_text(load_text(0x226d), x + 0x18, y + 0x16, 0);
    draw_text(load_text(0x226e), x + 0x18, y + 0x2c, 0);
    draw_picture(0x77, 0x162, y, 0x14, 0x14, icon_bar_pictures);
    fill_area(0x166, y + 4, 0xc, 0xc, 0xdf);
    draw_picture(0x6b, 0x162, y + 0x14, 0x14, 0x14, icon_bar_pictures);
    fill_area(0x166, y + 0x18, 0xc, 0xc, 0x27);
    draw_text(load_text(0x226f), 0x17a, y, 0);
    draw_text(load_text(0x2270), 0x17a, y + 0x14, 0);
}
