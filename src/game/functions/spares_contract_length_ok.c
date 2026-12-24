/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f07e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);

unsigned int spares_contract_length_ok(unsigned int team, unsigned int unused_supplier, int races)
{

    if (races < 0x10) {
        show_message(main_window, load_text(0x3aab), load_title(0x2221), 0);
    }
    else {
        if (0x30 < races) {
            show_message(main_window, load_text(0x270c), load_title(0x2221), 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
