/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f2e30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "supplier.h"

extern unsigned int supplier_kind;
extern unsigned int page_choice_2;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int panel_x;
extern unsigned int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int draw_supplier_offer_panel(void);
int supplier_offer_panel_action(void);
int sprintf();
int strcpy();

void show_supplier_offer_panel(unsigned int kind)
{
    unsigned int this_price;
    char title_a[52];

    supplier_kind = kind;
    switch(supplier_kind) {
    case 1:
        strcpy(title_a, load_text(0x22eb));
        this_price = tyre_suppliers[page_choice_2].price;
        break;
    case 2:
        strcpy(title_a, load_text(0x22f8));
        this_price = fuel_suppliers[page_choice_2].price;
        break;
    case 3:
        strcpy(title_a, load_text(0x3aaa));
        this_price = parts_suppliers[page_choice_2].price;
        break;
    case 4:
        strcpy(title_a, load_text(0x277e));
        this_price = security_firms[page_choice_2].price;
        break;
    }
    open_panel(title_a, 0x140, 0x118, 0, draw_supplier_offer_panel, supplier_offer_panel_action);
    panel_x = 200;
    panel_y = 0x34;
    add_panel_control(0, load_text(0x12f0), 0, 0, 2, 0x6f, 1, 0, 0x4100);
    add_panel_control(0, load_text(0x1ef1), 0, 0, 2, 99, 2, 0, 0x5000);
    add_panel_control(0, "", 0x119, 0x78, 2, 99, 0, 0, 8);
    add_panel_control(0, "", 0x105, 0x78, 2, 99, 0, 0, 0x10);
    add_panel_text_field(0xd7, 0x78, 0x104, 0x8c, 0, 3, "16", 0);
    sprintf(title_a, "%ld", this_price);
    add_panel_text_field(0xd7, 0xa0, 0x104, 0xb4, 0, 6, title_a, 0);
    show_panel(0);
}
