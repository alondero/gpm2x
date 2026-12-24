/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6600.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int tag_timer_proc;
extern unsigned int tag_timer_id;
int show_main_page(void);

void close_tag_page(void)
{
    if (tag_timer_proc != 0) {
    }

    tag_timer_proc = 0;
    if (tag_timer_id != 0) {
        if (KillTimer((HWND)0x0, tag_timer_id) != 0) {
            tag_timer_id = 0;
        }
    }
    show_main_page();
}
