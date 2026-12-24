/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00428040.

#include "text.h"

extern char draw_salary_panel[];
extern char salary_panel_action[];
extern char text_buffer[];
extern int app_instance;
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_salary_panel(void)
{

    return;
    open_panel(load_text(0x198d), 0x1e0, 0x100, 0, (int)draw_salary_panel, (int)salary_panel_action);
    add_panel_buttons(0x10);
    show_panel(0);
}
