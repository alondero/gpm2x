/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004534a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned int kept_choice;
extern int panel_y;
extern unsigned char text_buffer[];
extern int page_subject;
extern int panel_x;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int show_panel(unsigned char flags);
int draw_engine_terms_panel(void);
int engine_terms_panel_action(void);

void show_engine_terms_panel(void)
{
    int unread;

    unread = 0;
    kept_choice = page_subject;
    open_panel(load_text(0x242c), 0x140, 0xdc, 0, draw_engine_terms_panel, engine_terms_panel_action);
    panel_x = 0x10e;
    panel_y = 0xd8;
    add_panel_buttons(0x10);
    show_panel(0);
}
