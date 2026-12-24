/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507cc0.

#include "window.h"

extern unsigned char session_type;
extern int page_draw;
extern char ui_mode;
int draw_race_page();
int draw_two_cars_page();
void close_notice();
int open_notice();

int show_notice(int text, int kind, int answer)
{
    close_notice();
    if (ui_mode == 0xa) {
        return 0;
    }
    if (session_type != 0) {
        if (page_draw == (int)draw_two_cars_page || windows[0].page_draw == (int)draw_two_cars_page ||
            page_draw == (int)draw_race_page || windows[0].page_draw == (int)draw_race_page) {
        } else {
            return 0;
        }
    }
    open_notice(text, kind, answer);
}
