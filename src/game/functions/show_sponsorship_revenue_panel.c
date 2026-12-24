/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047bb50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int show_panel(unsigned char flags);
int draw_sponsorship_revenue_panel(void);
int sponsorship_revenue_panel_action(void);

void show_sponsorship_revenue_panel(void)
{

    open_panel(load_text(0x18b0), 0x1c4, 0x13a, 0, draw_sponsorship_revenue_panel, sponsorship_revenue_panel_action);
    add_panel_buttons(1);
    show_panel(0);
}
