/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004dcd80.

#include "text.h"
#include "mail.h"
#include "supplier.h"
#include "team.h"

extern int page_choice_3;
extern char text_buffer[];
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern int security_adviser_names[];
extern int draw_text();
extern int draw_coloured_panel_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_security_mail(int team)
{
    int title_a;
    int c;
    char text_10[200];
    int p;

    c = 0x8c;
    switch (mail[team][page_choice_3].values[0]) {
    case 2:
        draw_text(load_text(0x1018), 0x78, 0x64, 0);
        draw_text(load_text(0x238d), 0x78, c, 0);
        sprintf((int)text_10, load_text(0x22ad), (int)(security_firms[mail[team][page_choice_3].values[1]].name));
        c += 0x10;
        p = draw_text((int)text_10, 0x78, c, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_a = (int)title_buffer;
        sprintf((int)text_10, load_text(0x22a2), title_a);
        draw_text((int)text_10, 0x78, 0x57, 0);
        break;
    case 0:
        draw_text(load_text(0x1018), 0x78, 0x64, 0);
        sprintf((int)text_10, load_text(0x22a8), (int)(security_firms[mail[team][page_choice_3].values[1]].name));
        p = draw_text((int)text_10, 0x78, c, 0);
        draw_text(load_text(0x22ab), p, c, 0);
        c += 0x10;
        draw_text(load_text(0x22ac), 0x78, c, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_a = (int)title_buffer;
        sprintf((int)text_10, load_text(0x22a2), title_a);
        draw_text((int)text_10, 0x78, 0x57, 0);
        break;
    case 1:
        draw_text(load_text(0x1018), 0x78, 0x64, 0);
        draw_text(load_text(0x1019), 0x78, c - 0x10, 0);
        c += 0x10;
        draw_text(load_text(0x101a), 0x78, c, 0);
        c += 0x10;
        draw_text(load_text(0x101b), 0x78, c, 0);
        title_a = security_adviser_names[teams[team].security_adviser];
        sprintf((int)text_10, load_text(0x101c), title_a);
        draw_text((int)text_10, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(title_a, 0x122, c + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(title_a, 0x122, c + 0x32, 0);
}
