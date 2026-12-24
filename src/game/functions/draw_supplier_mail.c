/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004dd340.

#include "supplier.h"
#include "engine.h"
#include "text.h"
#include "mail.h"
#include "staff.h"

extern int find_engineer();
extern int sprintf();
extern char engineer_names[];
extern int draw_money();
extern int app_instance;
extern int trim_name();
extern int draw_text();
extern char text_colour;
extern char title_buffer[];
extern char engine_names[];
extern int draw_coloured_panel_text();
extern int page_choice_3;
extern char manufacturer_names[];
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern char text_buffer[];

void draw_supplier_mail(int team)
{
    int x;
    int title_7;
    int y;
    char trimmed[20];
    char the_text[200];

    y = 0x7c;
    switch (mail[team][page_choice_3].values[0]) {
    case 0:
        draw_text(load_text(0x22b3), 0x78, 0x64, 0);
        sprintf((int)the_text, load_text(0x22ae), (int)(parts_suppliers[mail[team][page_choice_3].values[1]].name));
        y += 0x10;
        x = draw_text((int)the_text, 0x78, y, 0);
        draw_text(load_text(0x22ab), x, y, 0);
        y += 0x10;
        draw_text(load_text(0x22ac), 0x78, y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_7 = (int)title_buffer;
        sprintf((int)the_text, load_text(0x22a2), title_7);
        draw_text((int)the_text, 0x78, 0x57, 0);
        break;
    case 1:
        draw_text(load_text(0x22b2), 0x78, 0x64, 0);
        sprintf((int)the_text, load_text(0x22af), (int)(tyre_suppliers[mail[team][page_choice_3].values[1]].name));
        y += 0x10;
        x = draw_text((int)the_text, 0x78, y, 0);
        draw_text(load_text(0x22ab), x, y, 0);
        y += 0x10;
        draw_text(load_text(0x22ac), 0x78, y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_7 = (int)title_buffer;
        sprintf((int)the_text, load_text(0x22a2), title_7);
        draw_text((int)the_text, 0x78, 0x57, 0);
        break;
    case 4:
        draw_text(load_text(0x22b1), 0x78, 0x64, 0);
        sprintf((int)the_text, load_text(0x22b0), (int)(fuel_suppliers[mail[team][page_choice_3].values[1]].name));
        y += 0x10;
        x = draw_text((int)the_text, 0x78, y, 0);
        draw_text(load_text(0x22ab), x, y, 0);
        y += 0x10;
        draw_text(load_text(0x22ac), 0x78, y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_7 = (int)title_buffer;
        sprintf((int)the_text, load_text(0x22a2), title_7);
        draw_text((int)the_text, 0x78, 0x57, 0);
        break;
    case 5:
        draw_text(load_text(0x22b3), 0x78, 0x64, 0);
        y += 0x10;
        draw_text(load_text(0x238c), 0x78, y, 0);
        sprintf((int)the_text, load_text(0x22ad), (int)(parts_suppliers[mail[team][page_choice_3].values[1]].name));
        y += 0x10;
        x = draw_text((int)the_text, 0x78, y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_7 = (int)title_buffer;
        sprintf((int)the_text, load_text(0x22a2), title_7);
        draw_text((int)the_text, 0x78, 0x57, 0);
        break;
    case 2:
        draw_text(load_text(0x22b2), 0x78, 0x64, 0);
        y += 0x10;
        draw_text(load_text(0x22b4), 0x78, y, 0);
        sprintf((int)the_text, load_text(0x22ad), (int)(tyre_suppliers[mail[team][page_choice_3].values[1]].name));
        y += 0x10;
        x = draw_text((int)the_text, 0x78, y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_7 = (int)title_buffer;
        sprintf((int)the_text, load_text(0x22a2), title_7);
        draw_text((int)the_text, 0x78, 0x57, 0);
        break;
    case 3:
        draw_text(load_text(0x22b1), 0x78, 0x64, 0);
        y += 0x10;
        draw_text(load_text(0x22b5), 0x78, y, 0);
        sprintf((int)the_text, load_text(0x22ad), (int)(fuel_suppliers[mail[team][page_choice_3].values[1]].name));
        y += 0x10;
        x = draw_text((int)the_text, 0x78, y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_7 = (int)title_buffer;
        sprintf((int)the_text, load_text(0x22a2), title_7);
        draw_text((int)the_text, 0x78, 0x57, 0);
        break;
    case 7:
        draw_text(load_text(0x2296), 0x78, 0x64, 0);
        trim_name((int)(manufacturer_names + mail[team][page_choice_3].values[1] * 0x14), (int)trimmed);
        sprintf((int)the_text, load_text(0x2297), (int)trimmed);
        y += 0x10;
        draw_text((int)the_text, 0x78, y, 0);
        y += 0x10;
        draw_text(load_text(0x2298), 0x78, y, 0);
        title_7 = (int)(engineer_names + engineers[find_engineer(team)].id * 0x14);
        sprintf((int)the_text, load_text(0x242a), title_7);
        draw_text((int)the_text, 0x78, 0x57, 0);
        break;
    case 6:
        draw_text(load_text(0x2299), 0x78, 0x64, 0);
        goto LAB_004de0e0;
        trim_name((int)(engine_names + mail[team][page_choice_3].values[1] * 0x14), (int)trimmed);
        sprintf((int)the_text, load_text(0x229a), (int)trimmed);
        y += 0x10;
        draw_text((int)the_text, 0x78, y, 0);
        y += 0x14;
        draw_money(load_text(0x229b), engines[mail[team][page_choice_3].values[1]].price * 3, 0x78, y, 0);
        goto LAB_004de1cd;
    LAB_004de0e0:
        ;
        trim_name((int)(engine_names + mail[team][page_choice_3].values[1] * 0x14), (int)trimmed);
        sprintf((int)the_text, load_text(0x229c), (int)trimmed);
        y += 0x10;
        draw_text((int)the_text, 0x78, y, 0);
        y += 0x10;
        draw_text(load_text(0x229d), 0x78, y, 0);
    LAB_004de1cd:
        ;
        title_7 = (int)(engineer_names + engineers[find_engineer(team)].id * 0x14);
        sprintf((int)the_text, load_text(0x242a), title_7);
        draw_text((int)the_text, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(title_7, 0x122, y + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(title_7, 0x122, y + 0x32, 0);
}
