/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00477ce0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern int page_choice_1;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char page_background;
extern unsigned char team_bar_shown;
int draw_text(unsigned char *text, int x, int y, int font);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int sprintf();

void draw_research_menu_page(void)
{

    char text [100];

    load_backdrop("td_rad.pcx", 0x14);
    save_screen();
    page_background = 0xff;
    text_colour = 0xb;
    draw_text(load_text(0x3b38), 0x1e, 0x23, 4);
    sprintf(text, load_text(0x1edc),
        &team_names + (unsigned int)teams[page_choice_1].name * 0x14);
    draw_text(text, 0x1e, 0x118, 0);
    (*(unsigned char *)((char *)&team_bar_shown)) = 0;
}
