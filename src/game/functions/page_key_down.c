/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044fa80.

#define WIN32_LEAN_AND_MEAN
#define tolower tolower_hidden
#include <windows.h>
#undef tolower
#include "control.h"

struct record_flag_bit {
    unsigned int enabled:1;
};

typedef int code();


extern int (*page_handler)();
extern int (*page_key_handler)();
extern int active_control;
extern int control_count;
extern int pressed_key;
extern int focused_control;
unsigned int key_matches(unsigned int key, unsigned int shortcut);
int show_help(void);
int draw_control(int control, unsigned int flags);
int show_control_pressed(int control, int pressed);
int hide_control_label(void);
int tolower();

void page_key_down(void)
{
    int candidate;
    int index;

    index = 0;
    if (((pressed_key == 0x20) || (pressed_key == 0xd)) && (focused_control != 0)) {
        hide_control_label();
        active_control = focused_control;
        draw_control(active_control, 0x40);
        goto function_done;
    dead_enter_scan:
        goto bottom_scan;
    }
    {
        if (pressed_key == 0x70) {
            show_help();
        }
        else if (pressed_key == 9) {
            candidate = focused_control + 1;
            for (index = 0; index < control_count; index = index + 1) {
                if (candidate >= control_count) {
                    candidate = 1;
                }
                if (page_controls[candidate].right - page_controls[candidate].left ==
                    0x3c) {
                    if (((struct record_flag_bit *)(&page_controls[candidate].flags))->enabled == 0) {
                        if (focused_control == candidate) {
                            focused_control = 0;
                            show_control_pressed(candidate, 1);
                        }
                        else {
                            hide_control_label();
                            index = focused_control;
                            focused_control = candidate;
                            show_control_pressed(index, 1);
                            show_control_pressed(focused_control, 1);
                            break;
                        }
                    }
                }
            candidate_next:
                candidate = candidate + 1;
            }
        }
    bottom_scan:
        if ((active_control != 0x270f) && (page_controls[active_control].type != 10)) goto function_done;
    scan_start:
        {
            for (index = 0; index < control_count; index = index + 1) {
                if (key_matches(page_controls[index].key, pressed_key) == 1) {
                    if (((struct record_flag_bit *)(&page_controls[index].flags))->enabled == 0) {
                        if (page_controls[index].type == 4) {
                            active_control = index;
                            (*page_handler)();
                            active_control = 9999;
                            return;
                        }
                        active_control = index;
                        draw_control(active_control, 0x40);
                        return;
                    }
                }
            scan_next:
                ;
            }
            pressed_key = tolower(pressed_key);
            if (page_key_handler != (code *)0x0) {
                (*page_key_handler)();
            }
        }
    }
function_done:
    ;
}
