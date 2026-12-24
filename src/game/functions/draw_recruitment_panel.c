/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041f210.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern int page_choice_1;
extern unsigned char text_buffer[];
extern char staff_kind;
extern int app_instance;
extern short current_year;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_recruitment_row(int row, int redraw);
int frame_controls(int first, int last, unsigned int flags);
int sprintf();

void draw_recruitment_panel(void)
{
    int this_dead_e6;
    int bound_7;
    int loop_index_4;
    char text_9[200];
    int the_base_index;
    int dead_39;
    unsigned int unread_8;

    the_base_index = 0;
    dead_39 = 0x39;
    unread_8 = 0x99;
    this_dead_e6 = 0xe6;
    frame_controls(3, 0x12, 1);
    switch(staff_kind) {
    case 4:
        draw_panel_text(load_text(0x193e), 0x14, 0x23, 0, 0xdc);
        break;
    case 5:
        draw_panel_text(load_text(0x193f), 0x14, 0x23, 0, 0xdc);
        break;
    case 6:
        draw_panel_text(load_text(0x1940), 0x14, 0x23, 0, 0xdc);
        break;
    case 7:
        draw_panel_text(load_text(0x1941), 0x14, 0x23, 0, 0xdc);
        break;
    }
    sprintf(text_9, load_text(0x200a), current_year + 1);
    draw_panel_text(text_9, 0x14, 0x14f, 0, 100);
    if (page_choice_1 == 0) {
        the_base_index = 0;
        bound_7 = 0xf;
    }
    else {
        the_base_index = 0x10;
        bound_7 = 0x1f;
    }
    switch(staff_kind) {
    case 4:
        for (loop_index_4 = the_base_index - 1; loop_index_4 < bound_7; loop_index_4 = loop_index_4 + 1) {
            draw_recruitment_row(loop_index_4 - the_base_index, 0);
        }
        break;
    case 5:
        for (loop_index_4 = the_base_index - 1; loop_index_4 < bound_7; loop_index_4 = loop_index_4 + 1) {
            draw_recruitment_row(loop_index_4 - the_base_index, 0);
        }
        break;
    case 6:
        for (loop_index_4 = the_base_index - 1; loop_index_4 < bound_7; loop_index_4 = loop_index_4 + 1) {
            draw_recruitment_row(loop_index_4 - the_base_index, 0);
        }
        break;
    case 7:
        for (loop_index_4 = the_base_index - 1; loop_index_4 < bound_7; loop_index_4 = loop_index_4 + 1) {
            draw_recruitment_row(loop_index_4 - the_base_index, 0);
        }
        break;
    }
}
