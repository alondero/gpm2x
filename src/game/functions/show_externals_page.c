/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004572b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern short page_context;
extern short race_index;
extern unsigned char season_number;
extern char text_buffer[];
extern unsigned int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int app_instance;
extern int control_count;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page_busy(unsigned int flags);
int dim_control(int control, int redraw);
int disable_control(int control);
int add_icon_bar(void);
int draw_externals_page(void);
int externals_page_action(void);
int show_advice_panel(int advice);

void show_externals_page(void)
{

    int control;

    control_pictures = page_button_pictures;
    if ((page_context == 5) || (page_context == 7)) {
        open_page(draw_externals_page, externals_page_action, no_key_action);
    }
    else {
        open_page(draw_externals_page, externals_page_action, ignore_key);
    }
    if (page_context == 6) {
        add_control(0, "", 0x23a, 0x167, 4, 0x6c, 0, 0xfffffff5, 0);
        add_control(0, "", 0x23a, 0x135, 4, 0x6c, 0, 0xfffffff3, 0);
    }
    else {
        add_control(0, "", 0x23a, 0x167, 0, 0x6c, 0, 0xfffffff5, 0);
        add_control(0, load_text(0x19e7), 0x1e0, 0x1a9, 2, 0x70, 1, 0, 0);
        disable_control(-1 + control_count);
    }
    if ((page_context == 5) || (page_context == 7)) {
        disable_control(-1 + control_count);
        disable_control(-2 + control_count);
    }
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 0xfffffff7, 0);
    add_control(0, "", 0x92, 0x1a9, 0, 0x20, 0, 0, 2);
    if ((page_context == 5) || (page_context == 6)) {
        disable_control(control_count - 1);
    }
    add_control(0, "", 0xb6, 0x41, 0, 0x33, 0, 1, 0);
    add_control(0, "", 0x106, 0x41, 0, 0x32, 0, 3, 0);
    add_control(0, "", 0xb6, 0xf5, 0, 0x31, 0, 5, 0);
    add_control(0, "", 0x1a6, 0x41, 0, 0x34, 0, 7, 0);
    add_control(0, "", 0x156, 0x41, 0, 0x35, 0, 9, 0);
    add_control(0, "", 0, 0, 0, 0x36, 0, 0xb, 0);
    disable_control(control_count - 1);
    add_control(0, "", 0xb6, 0x9b, 0, 0x37, 0, 0xd, 0);
    add_control(0, "", 0xb6, 0x14f, 0, 0x38, 0, 0xf, 0);
    if ((page_context == 5) || (page_context == 7)) {
        add_control(0, "", 0x23a, 0x135, 0, 0x61, 0, 0xfffffff9, 0);
        if (page_context == 7) {
            disable_control(control_count - 1);
        }
        add_control(0, "", 0, 0, 0, 0x77, 0, 0x15, 0);
        disable_control(control_count - 1);
        add_control(0, "", 0x43, 0x3a, 1, 0, 0, 0x57, 0x8000);
        add_control(0, "", 0x23a, 0x167, 4, 0x6e, 0, 0xfffffff3, 0);
    }
    else {
        add_control(0, "", 0x23a, 0xd1, 0, 0x61, 0, 0xfffffff9, 0);
        if ((((page_context == 0) && (teams[player_team].tests_today == 0)) &&
            (race_index == 0)) && (season_number == 0)) {
            disable_control(control_count - 1);
        }
        add_control(0, "", 0x23a, 0x135, 0, 0x77, 0, 0x15, 0);
        add_control(0, "", 0x43, 0x3a, 1, 0, 0, 0x57, 0x8000);
        add_control(0, "", 0x23a, 0x103, 4, 0x6e, 0, 0xfffffff3, 0);
    }
    if (page_context == 6) {
        for (control = 5; control < control_count; control = control + 1) {
            disable_control(control);
        }
    }
    else if ((page_context == 5) || (page_context == 7)) {
        disable_control(0xf);
    }
    if ((teams[player_team].difficulty != 0) && (page_context != 6)) {
        dim_control(1, 0);
    }
    if (page_context == 0) {
        add_icon_bar();
    }
    show_page_busy(0);
    if (page_context == 0) {
        show_advice_panel(0x17);
    }
}
