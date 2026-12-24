/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00453530.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "engine.h"

extern unsigned char currency_glyph;
extern unsigned char manufacturer_names;
extern int panel_y;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int page_subject;
extern int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
char * trim_name(char *name, char *trimmed);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_engine_terms_panel(void)
{
    int x;
    unsigned int unread_2;
    char text [132];
    unsigned char trimmed_2 [92];

    unread_2 = 0;
    sprintf(text, load_text(0x2222), trim_name(&manufacturer_names + engines[page_subject].manufacturer * 0x14, trimmed_2));
    draw_panel_text(text, 0x14, 0x1e, 0, 100);
    if (engines[page_subject].price == 0) {
        draw_panel_text(load_text(0x2223), 0x14, 0x3c, 0, 0xdc);
    }
    else {
        draw_panel_text(load_text(0x2224), 0x14, 0x3c, 0, 0xdc);
        sprintf(text, load_text(0x2225), (unsigned int)currency_glyph);
        x = draw_panel_text(text, 0x14, 0x4b, 0, 0xdc);
        text_colour = 0xb;
        x = draw_money("", engines[page_subject].price, x,
            panel_y + 0x4b, 0);
        draw_panel_text(".", x, 0x4b, 0, 0xdc);
        draw_panel_text(load_text(0x2226), 0x14, 0x6e, 0, 0xdc);
    }
}
