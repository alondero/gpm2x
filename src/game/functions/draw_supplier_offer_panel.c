/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f3110.

#include "supplier.h"
#include "text.h"
#include "team.h"

extern int page_choice_2;
extern char text_colour;
extern int supplier_kind;
extern char team_names[];
extern int app_instance;
extern char text_buffer[];
extern int draw_panel_text();
extern int draw_box();
extern int draw_approximate_price();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_supplier_offer_panel(void)
{
    int count_8;
    int the_team;
    char text_k[152];
    int b;
    int a;
    int supplier_now;
    int count;

    the_team = 0;
    b = 0x32;
    count = 0;
    a = 0x28;
    draw_box(0xd4, 0xa6, 0x125, 0x59, 3);
    text_colour = 0xdc;
    switch (supplier_kind) {
    case 1:
        sprintf((int)text_k, load_text(0x22ec), (int)(tyre_suppliers[page_choice_2].name));
        supplier_now = teams[the_team].tyre_supplier;
        break;
    case 2:
        sprintf((int)text_k, load_text(0x22ec), (int)(fuel_suppliers[page_choice_2].name));
        supplier_now = teams[the_team].fuel_supplier;
        break;
    case 3:
        sprintf((int)text_k, load_text(0x22ec), (int)(parts_suppliers[page_choice_2].name));
        supplier_now = teams[the_team].parts_supplier;
        break;
    case 4:
        sprintf((int)text_k, load_text(0x22ec), (int)(security_firms[page_choice_2].name));
        supplier_now = teams[the_team].security_adviser;
        break;
    }
    draw_panel_text((int)text_k, 0xf, 0x1e, 0, 0xdc);
    text_colour = 0xb;
    count_8 = 0;
    for (; the_team < 0xd; the_team++) {
        if (teams[the_team].control != 2) {
            if (count == 3) {
                count = 0;
                b += 0x14;
            }
            switch (supplier_kind) {
            case 1:
                supplier_now = teams[the_team].tyre_supplier;
                break;
            case 2:
                supplier_now = teams[the_team].fuel_supplier;
                break;
            case 3:
                supplier_now = teams[the_team].parts_supplier;
                break;
            case 4:
                supplier_now = teams[the_team].security_adviser;
                break;
            }
            if (supplier_now == page_choice_2) {
                draw_panel_text((int)(team_names + teams[the_team].name * 0x14), count * 0x5a + a, b, 0, text_colour);
                count++;
                count_8++;
            }
        }
    }
    if (count_8 == 0) {
        draw_panel_text(load_text(0x3b7d), a, b, 0, 0xb);
    }
    draw_panel_text(load_text(0x270e), 0x12, 0x78, 0, 0xdc);
    draw_panel_text(load_text(0x3aa6), 0x12, 0x9b, 0, 0xdc);
    draw_approximate_price(0);
}
