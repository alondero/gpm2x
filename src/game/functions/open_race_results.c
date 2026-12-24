/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e85a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern short race_index;
extern unsigned char season_number;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
int close_panel(unsigned char flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_race_results_page(void);

void open_race_results(void)
{

    if ((race_index == 0) && (season_number == 0)) {
        show_message(main_window, load_text(0x1b95), load_title(0x1b96), 0x30);
        return;
    }
    else {
        close_panel(4);
    }
    show_race_results_page();
}
