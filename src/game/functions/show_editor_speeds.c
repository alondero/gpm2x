/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00525030.

#include "course.h"

extern int editor_left_position;
extern int editor_right_position;
extern char page_text[];
extern int window_handle;
void push_window();
int sprintf();
void show_page();
void store_window();
void pop_window();

void show_editor_speeds()
{
    push_window(1);
    sprintf((char *)((int)&page_text[0] + 0x32), "%d", course.points[editor_left_position].speed);
    sprintf((char *)((int)&page_text[0] + 0x64), "%d", course.points[editor_right_position].speed);
    show_page(0);
    store_window(1, window_handle);
    pop_window();
}
