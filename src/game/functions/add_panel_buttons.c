/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00405c90.

#include "text.h"

extern char text_buffer[];
extern int app_instance;
extern int add_panel_control();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void add_panel_buttons(int buttons)
{

    if ((buttons & 1) != 0 || (buttons & 4) != 0) {
        add_panel_control(0, load_text(0x12f0), 0, 0, 2, 0x6f, 1, 0, 0x4100);
    }
    if ((buttons & 2) != 0) {
        add_panel_control(0, load_text(0x12f0), 0, 0, 2, 0x6f, 1, 0, 0x4100);
        add_panel_control(0, load_text(0x12f1), 0, 0, 2, 0x63, 1, 0, 0x5000);
    }
    else {
        if ((buttons & 4) != 0) {
            add_panel_control(0, load_text(0x12f2), 0, 0, 2, 0x70, 1, 0, 0x5000);
            add_panel_control(0, load_text(0x12f3), 0, 0, 2, 0x6e, 1, 0, 0x6000);
        }
        else {
            if ((buttons & 8) != 0) {
                add_panel_control(0, load_text(0x12f4), 0, 0, 2, 0x79, 1, 0, 0x4100);
            }
            else {
                if ((buttons & 0x10) != 0) {
                    add_panel_control(0, load_text(0x12f4), 0, 0, 2, 0x79, 1, 0, 0x5000);
                    add_panel_control(0, load_text(0x12f5), 0, 0, 2, 0x6e, 1, 0, 0x4100);
                }
            }
        }
    }
}
