/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040a770.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern int main_window;
extern int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int sprintf();

void show_about_message(void)
{

    char this_text [400];

    sprintf(this_text, "%s %s\n\n%s", load_text(0x1298), "1.02b", load_title(0x251c));
    show_message(main_window, this_text, load_title(0x1299), 0x30);
}
